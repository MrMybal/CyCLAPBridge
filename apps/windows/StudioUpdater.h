// SPDX-License-Identifier: MIT
#pragma once

#include <cymcp/process.hpp>
#include <windows.h>
#include <future>
#include <optional>
#include <string_view>

namespace cybridge::studio {

class StudioUpdater {
public:
    enum class Installation { portable, incomplete, managed };
    struct Event {
        enum class Kind { error, available, quit_for_rollback };
        Kind kind;
        std::string text;
    };

    explicit StudioUpdater(const std::filesystem::path& installRoot);
    ~StudioUpdater();

    Installation installation() const { return installation_; }
    bool busy() const { return worker_.valid() || windowJob_; }
    bool initializing() const;
    void start(bool automaticCheck);
    std::optional<Event> poll(std::string_view locale);
    bool showUpdateWindow(std::string_view locale);

private:
    enum class Task { startup, confirm, check };
    struct Result {
        int code;
        cymcp::Json event;
    };

    void run(Task task);
    bool launchWindow(std::wstring_view action, std::string_view locale);

    std::filesystem::path engine_, ui_;
    Installation installation_ = Installation::portable;
    bool automaticCheck_ = false;
    Task task_ = Task::startup;
    cymcp::Cancellation cancel_;
    std::future<Result> worker_;
    HANDLE windowJob_ = nullptr;
};

}
