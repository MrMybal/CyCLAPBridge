---
id: studio
title: Create a wrapper
description: Select a source and deliver a compiled plugin in another format.
section: User guide
parent: overview
order: 10
revision: 9
previous: quickstart#load
next: distribution#files
---

```image
{"id":"studio-interface","src":"assets/studio-en.png","alt":"Studio conversion form with source and target format selection","controls":"minimal"}
```

## Select the input {#input}

```steps
{
  "items": [
    {
      "title": "Choose the formats",
      "body": "In Studio, select the source format on the left and the target on the right. See the [format matrix](doc:formats#matrix) for platform limits.",
      "result": "The form is ready for an input in the selected format."
    },
    {
      "title": "Select the plugin or script",
      "body": "Use **File** for a plugin file or JSFX source, or **Bundle** for a plugin directory.",
      "result": "Studio displays the selected path under **Input plugin**."
    },
    {
      "title": "Name the result",
      "body": "Choose a new destination folder and set **Output name**.",
      "troubleshooting": "If the folder exists, choose [a new destination](doc:troubleshooting#conversion)."
    }
  ]
}
```

Want a known input to try? Follow the [JSFX-to-CLAP walkthrough](doc:quickstart).

## Include resources {#resources}

The optional resource/import directory must contain the selected input and its associated files. Their relative paths are preserved. This is useful for JSFX imports, images and plugin resources. Choose a destination outside that source directory. Banks, external dependencies and publisher authorizations remain the plugin's responsibility.

## Generate and compile {#build}

Choose **Convert**. Studio prepares its components, runs the conversion in the background and delivers the compiled plugin, payload and notices to the selected output folder. Read the conversion log if it fails. The app is already compiled; plugin conversion still needs CMake 3.27+ and a native C++20 toolchain. Under Windows, install Visual Studio 2022 Desktop development with C++ and a Windows SDK. Common installed CMake locations are detected automatically.

For LV2 output, conversion runs a metadata helper that loads the plugin. This helper is not a security sandbox.

After success, **Open result** opens the artifacts directory. Keep the wrapper, its `CyCLAPBridge-payload` and `CyCLAPBridge-licenses` together. Nothing is automatically installed in a DAW's plugin folders. Follow the DAW's normal discovery procedure when installing the complete result.

If a build fails, start with the exact error in **Conversion log**. See the [conversion checks](doc:troubleshooting#conversion). After a successful build, use [the loading checks](doc:troubleshooting#loading) if the DAW cannot find the wrapper.

## Select a plugin inside a module {#selection}

Studio uses the first compatible plugin in a multi-plugin module by default. Enter its CLAP ID, LV2 URI or VST3 class ID in **Plugin ID (optional)** under **Advanced options** to select a particular plugin. The [CLI](doc:cli#selection) provides the equivalent `--plugin-id` option and additional Apple bundle options.

## Language, theme and tools {#settings}

Choose English or French and a theme at the top. Preferences are saved in the operating system’s per-user configuration directory. The shared file browser works on local filesystem roots; full paths can also be pasted into the fields. Advanced options select a plugin ID and let you override CMake, generator, architecture and configuration when needed.

## Updates on Windows {#updates}

Open **Updates** in a managed installation. CyInstaller checks for releases and shows the options to apply or defer a verified update. Let any conversion finish before applying an update. Keep projects and converted plugins in your own folders. If CyInstaller needs repair, run the offline setup obtained from the trusted distribution source.

## Assistants in Studio {#assistants}

### Connect the integrated chat {#chat}

```steps
{
  "items": [
    {
      "title": "Try the local demo",
      "body": "Open **Chat** and expand **Providers**. Select **Demo / Markdown (no AI)**, then choose **Connect / New chat**.",
      "result": "You can send a message and try the chat controls locally."
    },
    {
      "title": "Choose an AI provider",
      "body": "Choose **Detect providers** or select a provider manually. Use a signed-in native CLI, a configured API key environment variable, or the endpoint of a running local model service. Choose a model if Studio offers a list and connect again.",
      "result": "A reply streams into the chat. **Stop** cancels the current reply.",
      "troubleshooting": "Check the provider's sign-in, endpoint or API key environment variable, then reconnect."
    },
    {
      "title": "Use Studio tools",
      "body": "With a tool-capable provider, keep **Give this chat access to Studio tools** selected when connecting. Ask for an inspection or conversion and include the relevant paths. Review the request and choose **Run request** or **Decline**.",
      "result": "The assistant receives a job ID to track the request. Only approve plugin files you trust."
    }
  ]
}
```

Turn on **Save chat history locally** before connecting to save each turn. To resume, select the same provider, enter the saved **History ID**, and choose **Restore saved chat**.

### Connect an external MCP client {#mcp}

For an external assistant on the same machine, expand **External assistants (MCP)**, choose a profile and start the server. **Copy MCP connection** provides the loopback address. For a token profile, it also includes the Bearer header.

| Profile | Bearer token | Confirm inspections and conversions |
| --- | --- | --- |
| **Free** (default) | No | No |
| **Local controlled** | No | Yes |
| **Token only** | Yes | No |
| **Protected** | Yes | Yes |

CyMCPHub can identify a running server from `/.well-known/cymcp`, even if the profile requires a token for tool calls.

The server is off when Studio starts. Stop it before switching profiles. Studio saves the choice in `Studio.ini` under `mcp_access_profile`. Existing settings without a profile use Free. Only processes on the same computer can use the listener at `127.0.0.1`. Keep tokens private and copy the connection again after restarting the server.

| Tool | What the assistant can do |
| --- | --- |
| `list_formats` | Read the available inspection formats and conversion directions on this platform. |
| `inspect_plugin` | Request metadata and audio bus/parameter counts for a plugin file, bundle or JSFX script. |
| `convert_plugin` | Request a compiled wrapper. Supply the source and target formats, an absolute input path and a new absolute output folder. Optional fields select a plugin ID, wrapper name, resource folder or Apple bundle ID. |
| `get_job` | Check a request by ID and read its result, error or build log. |

### Scope of the MCP tools {#assistant-scope}

Inspections and conversions return a job ID immediately. Use `get_job` to read the final status or the build log. A successful conversion produces the same result as **Convert**.

Studio validates arguments in every profile. The integrated chat and the profiles with confirmation show the request before running it. **Decline** leaves the input and destination untouched. Conversion jobs have no cancel or resume operation. The eight most recent assistant job results are available during the Studio session.

External clients call the published Studio tools. File picking, opening folders and changing appearance remain Studio interface actions. For CLI automation, see [Call Studio tools](doc:cli#tools).
