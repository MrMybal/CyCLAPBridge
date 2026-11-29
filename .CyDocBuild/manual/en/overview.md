---
id: overview
title: CyCLAPBridge
description: Choose a conversion workflow, or embed plugin hosting in a DAW.
section: User guide
order: 0
previous:
next: quickstart#prepare
revision: 4
---

## Start here {#getting-started}

CyCLAPBridge lets you use an existing audio effect in another plugin format or integrate plugin hosting into a DAW. This manual covers the 0.2.3 sources.

| I want to… | Start with |
| --- | --- |
| Convert an effect with the desktop app | [Build a first wrapper](doc:quickstart#prepare), then [Studio conversion options](doc:studio#input). |
| Inspect or convert from a terminal | [Command line](doc:cli#inspect). |
| Check whether a format or platform is supported | [Format matrix](doc:formats#matrix). |
| Load plugins from my C++20 DAW | [Integrate the static library](doc:library#link). |
| Find out why a result did not work | [Troubleshooting](doc:troubleshooting). |

## Open the tools {#tools}

On Windows, a managed installation starts with the offline CyInstaller setup. For a portable copy, extract the whole package and launch `CyCLAPBridgeStudio.exe` from its root. Leave the `Resources` folder beside the executable. Studio includes the CLI when it was built with the application.

Press **F1** for contextual help. To read separately, open `Documentation.html` with its `DocData` folder beside it. Use the search field or Ctrl+K to jump to a matching heading. The language selector switches this manual between English and French.

## Understand the wrapper {#wrapper}

Choose an input and a target format. The built wrapper presents the target API to the DAW and uses the original plugin or JSFX script to process audio. The original payload, resources and notices accompany the result. See [what to keep and distribute](doc:distribution#files).

```diagram
{
  "type": "flow",
  "title": "From source file to plugin",
  "description": "Studio or the CLI builds the wrapper. The DAW loads the result with its accompanying files.",
  "nodes": [
    {
      "id": "source",
      "label": "Plugin or script",
      "x": 0,
      "y": 0
    },
    {
      "id": "conversion",
      "label": "Studio or CLI",
      "x": 260,
      "y": 0
    },
    {
      "id": "output",
      "label": "Wrapper and payload",
      "x": 520,
      "y": 0
    }
  ],
  "edges": [
    {
      "from": "source",
      "to": "conversion"
    },
    {
      "from": "conversion",
      "to": "output"
    }
  ]
}
```

## Hosting process {#process}

The DAW chooses where CyCLAPBridge runs. When the DAW hosts a plugin in a worker, the DAW owns worker lifecycle, IPC, crash recovery and sandboxing. Plugin handles, audio spans and C++ objects belong to the process that created them. Foreign plugins and scripts retain their own real-time behavior. See [thread and lifecycle responsibilities](doc:library#lifecycle).

## Platform applications {#platforms}

Windows x64 is the validated Studio target. Linux builds use `CyCLAPBridgeStudio` and the prepared macOS build uses `CyCLAPBridgeStudio.app`. Native Linux and macOS validation is pending. On macOS, the app bundle keeps the manual and conversion components in `Contents/Resources/CyCLAPBridge`. The static library and headers are available through the separate developer installation.

Running the app requires a desktop OpenGL context. Building a wrapper also needs CMake 3.27+ and a native C++20 toolchain. Start with the [Windows prerequisites and example](doc:quickstart#prepare).
