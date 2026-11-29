---
id: quickstart
title: Build a first wrapper
description: Convert a small stereo JSFX effect to CLAP and locate it in a DAW.
section: User guide
parent: overview
order: 5
previous: overview#getting-started
next: studio#input
revision: 1
---

This walkthrough builds a CLAP wrapper for a small stereo gain effect on Windows. Use [Studio](doc:studio) for the steps below or follow the [terminal workflow](doc:cli#convert).

## Prepare the example {#prepare}

You need Studio, CMake 3.27+, Visual Studio 2022 with **Desktop development with C++** and a Windows SDK. To test loading, use a DAW that supports CLAP.

Save the sample as `Gain.jsfx` in a folder for your own audio files. It leaves both channels unchanged at the default gain of 1.

```text
desc:CyBridge JSFX Gain
slider1:1<0,2,0.01>Gain
in_pin:Left
in_pin:Right
out_pin:Left
out_pin:Right
@sample
spl0 *= slider1;
spl1 *= slider1;
```

## Convert to CLAP {#convert}

```steps
{
  "items": [
    {
      "title": "Select the source and target",
      "body": "Choose **JSFX** as the source and **CLAP** as the target. Under **Input plugin**, use **File** to open `Gain.jsfx`.",
      "result": "The form displays the full path to `Gain.jsfx`."
    },
    {
      "title": "Set the destination",
      "body": "Enter a new output folder outside the application's installation and set **Output name** to `BridgeGain`.",
      "result": "The path identifies the new folder Studio will create.",
      "troubleshooting": "If the folder already exists, choose [a different destination](doc:troubleshooting#conversion)."
    },
    {
      "title": "Build and open the result",
      "body": "Click **Convert**. When the build finishes, click **Open result**.",
      "result": "The result contains `BridgeGain.clap` together with its payload and notices.",
      "troubleshooting": "Read the first error in **Conversion log** and follow the [build checks](doc:troubleshooting#conversion)."
    }
  ]
}
```

## Load the effect in your DAW {#load}

Keep the complete result together and place it where your DAW scans for CLAP plugins. Rescan. When the effect appears, insert it on a track and move **Gain**. At 1 the signal should pass through at its original level. For scan and loading issues, see [Plugin loading](doc:troubleshooting#loading).
