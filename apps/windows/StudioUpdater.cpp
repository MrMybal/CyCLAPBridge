// SPDX-License-Identifier: MIT
#include "StudioUpdater.h"

namespace cybridge::studio {
namespace fs = std::filesystem;
using namespace std::chrono_literals;

StudioUpdater::StudioUpdater(const fs::path& installRoot) {
    if (installRoot.empty() || !installRoot.is_absolute()) return;
    const auto directory = installRoot / "_cyinstall";
    std::error_code ec;
    if (!fs::exists(directory, ec) && !ec) return;
    installation_ = Installation::incomplete;
    engine_ = directory / "cyinstall.exe";
    ui_ = directory / "cyinstall-ui.exe";
    if (fs::is_regular_file(engine_, ec) && fs::is_regular_file(ui_, ec) &&
        fs::is_regular_file(directory / "cyinstaller.json", ec) &&
        fs::is_regular_file(directory / "app-install.json", ec))
        installation_ = Installation::managed;
}

StudioUpdater::~StudioUpdater() {
    cancel_.cancel();
    if (windowJob_) CloseHandle(windowJob_);
}

bool StudioUpdater::initializing() const {
    return worker_.valid() && task_ != Task::check;
}

void StudioUpdater::start(bool automaticCheck) {
    if (installation_ != Installation::managed) return;
    automaticCheck_ = automaticCheck;
    run(Task::startup);
}

void StudioUpdater::run(Task task) {
    task_ = task;
    cymcp::ProcessOptions options;
    options.executable = engine_;
    options.cwd = engine_.parent_path();
    options.max_line_bytes = 64 * 1024;
    options.max_queue_bytes = 256 * 1024;
    options.arguments = {"--json"};
    switch (task) {
    case Task::startup: options.arguments.push_back("startup"); break;
    case Task::confirm: options.arguments.push_back("confirm"); break;
    case Task::check: options.arguments.insert(options.arguments.end(), {"check", "--auto"}); break;
    }
    auto cancellation = cancel_.child();
    cancellation.deadline = cymcp::Clock::now() + (task == Task::check ? 90s : 10s);
    worker_ = std::async(std::launch::async, [options = std::move(options), cancellation] {
        cymcp::Process child(options);
        child.close_input();
        cymcp::ProcessLine line;
        cymcp::Json result;
        while (child.next(line, cancellation)) {
            if (line.stderr_stream) continue;
            auto event = cymcp::Json::parse(line.text, nullptr, false);
            if (event.is_object() && event.value("type", cymcp::Json{}) == "result")
                result = std::move(event);
        }
        return Result{child.wait(cancellation), std::move(result)};
    });
}

std::optional<StudioUpdater::Event> StudioUpdater::poll(std::string_view locale) {
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION accounting{};
    if (windowJob_ &&
        QueryInformationJobObject(windowJob_, JobObjectBasicAccountingInformation,
                                  &accounting, sizeof(accounting), nullptr) &&
        accounting.ActiveProcesses == 0) {
        CloseHandle(windowJob_);
        windowJob_ = nullptr;
    }
    if (!worker_.valid() || worker_.wait_for(0s) != std::future_status::ready) return {};
    using Kind = Event::Kind;
    try {
        const auto result = worker_.get();
        if (!result.event.is_object() || result.event.value("code", -1) != result.code)
            return Event{Kind::error, "CyInstaller did not return a valid result ("
                                     + std::to_string(result.code) + ")."};
        if (task_ == Task::startup && result.code == 103) {
            if (launchWindow(L"startup", locale)) return Event{Kind::quit_for_rollback, {}};
            return Event{Kind::error, "Could not open the CyInstaller recovery window."};
        }
        if (task_ == Task::check && (result.code == 100 || result.code == 102))
            return Event{Kind::available, result.event.value("latest_version", std::string{})};
        if (result.code != 0)
            return Event{Kind::error, result.event.value("message", std::string{"CyInstaller error."})};
        if (task_ == Task::startup) run(Task::confirm);
        else if (task_ == Task::confirm && automaticCheck_) run(Task::check);
    } catch (const std::exception& error) {
        return Event{Kind::error, cymcp::redact_error_message(error.what())};
    }
    return {};
}

bool StudioUpdater::showUpdateWindow(std::string_view locale) {
    return installation_ == Installation::managed && !busy() && launchWindow(L"update ui", locale);
}

bool StudioUpdater::launchWindow(std::wstring_view action, std::string_view locale) {
    // All parameters are fixed commands, a controlled locale and this instance's PID.
    std::wstring command = L"\"" + ui_.native() + L"\" --lang ";
    command += locale == "fr" ? L"fr " : L"en ";
    command += action;
    command += L" --wait-pid " + std::to_wstring(GetCurrentProcessId()) + L" --relaunch";

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const auto directory = ui_.parent_path();
    // CyInstaller moves the update window out of the install directory before
    // replacing files. Track its descendants and let them survive Studio's exit.
    const auto job = CreateJobObjectW(nullptr, nullptr);
    if (!job) return false;
    constexpr DWORD flags = DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP | CREATE_SUSPENDED;
    auto launch = [&](DWORD mode) {
        auto line = command;
        return CreateProcessW(ui_.c_str(), line.data(), nullptr, nullptr, FALSE, mode, nullptr,
                              directory.c_str(), &startup, &process) != FALSE;
    };
    if (!launch(flags | CREATE_BREAKAWAY_FROM_JOB) && !launch(flags)) {
        CloseHandle(job);
        return false;
    }
    const bool started = AssignProcessToJobObject(job, process.hProcess) &&
                         ResumeThread(process.hThread) != static_cast<DWORD>(-1);
    if (!started) TerminateProcess(process.hProcess, 1);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    if (!started) {
        CloseHandle(job);
        return false;
    }
    windowJob_ = job;
    return true;
}

}
