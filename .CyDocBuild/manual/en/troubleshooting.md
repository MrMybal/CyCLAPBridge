---
id: troubleshooting
title: Troubleshooting
description: Recover from build, plugin loading, assistant, update and offline help problems.
section: Help
order: 70
previous:
next:
revision: 1
---

Choose the symptom you see. The **Conversion log** gives the exact build error when a wrapper fails to generate.

## Studio cannot build the wrapper {#conversion}

| Symptom | Check and fix | Expected result |
| --- | --- | --- |
| CMake is missing or the compiler cannot be found | Run `cmake --version`. Install CMake 3.27+ and the native C++ toolchain. On Windows, check the Visual Studio C++ desktop workload and a Windows SDK. In **Advanced options**, select the CMake executable if automatic detection missed it. | The conversion log shows CMake configuring the project. |
| The output folder already exists | Choose a new directory outside the input and its resource folder. Keep the earlier result while trying the new path. | Studio writes the result to the new directory. |
| The selected direction is unavailable | Check the [format matrix](doc:formats#matrix). AU builds require macOS, and AUv3 also requires Xcode. Run `cyclapbridge-cli capabilities` to see what the current build offers. | The selected direction is available on the current system. |

## The DAW cannot find or load the plugin {#loading}

Check that the DAW supports the wrapper's format and architecture. Keep the wrapper, payload, resources and notices together, including anything stored inside a bundle. Use a plugin folder recognized by the DAW and rescan. A successful scan lists the wrapper as an available plugin. If the DAW finds it but cannot load it, read its scan log and check the [complete result layout](doc:distribution#files).

## Studio tools are unavailable to my assistant {#mcp}

For the integrated chat, connect to a provider that supports tools with **Give this chat access to Studio tools** selected. For an external client, start the [local MCP server](doc:studio#mcp) and copy its current connection. If the client reports HTTP 401 in a token profile, use the current Bearer token from the clipboard connection. A successful connection can list the Studio tools.

If a request returns `awaiting_approval`, review it in Studio and choose **Run request**. Then query `get_job` with the returned ID. Use the final status for the result or the error.

## Updates are unavailable {#updates}

The **Updates** action is available on a managed Windows installation. Open the offline setup from your distribution source to install a managed copy or repair its engine. Online updates require the signed release files to be available. See [Updates on Windows](doc:studio#updates).

## The local manual is blank or cannot open {#help}

Open `Documentation.html` from the complete `Documentation` folder, with `DocData` directly beside it. In Studio, **F1** opens [the conversion form guide](doc:studio#input) or [the assistant guide](doc:studio#assistants), depending on the active view. A usable manual shows the navigation tree, both languages and local search. If a copy is incomplete, restore the entire folder from the application package.
