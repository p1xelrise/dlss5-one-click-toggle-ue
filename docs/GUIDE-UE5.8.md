# Step-by-step guide: DLSS 5 with a one-click toggle in Unreal Engine 5.8

This guide takes you from an empty project to switching DLSS 5 on and off with one click. It takes about 15 minutes,
most of it downloading.

> This is an unofficial community guide. It is not affiliated with NVIDIA, Epic Games, or the DLSS5ForUE5 author.
> See [NOTICE.md](../NOTICE.md).

## Contents

1. [How the pieces fit together](#1-how-the-pieces-fit-together)
2. [Check your PC](#2-check-your-pc)
3. [Download the three parts](#3-download-the-three-parts)
4. [Install NVIDIA DLSS (where to put it)](#4-install-nvidia-dlss-where-to-put-it)
5. [Install DLSS5ForUE5](#5-install-dlss5forue5)
6. [Install the One-Click Toggle](#6-install-the-one-click-toggle)
7. [First launch and using it](#7-first-launch-and-using-it)
8. [Troubleshooting](#8-troubleshooting)
9. [Building from source (other engine versions)](#9-building-from-source-other-engine-versions)
10. [Uninstalling](#10-uninstalling)
11. [Shipping a game? Read this](#11-shipping-a-game-read-this)

---

## 1. How the pieces fit together

```
 ┌─────────────────────────────┐
 │  DLSS 5 One-Click Toggle    │  ← this project: button / hotkey / console / Blueprint
 └──────────────┬──────────────┘
                │ sets r.DLSS5.Enable = 1 / 0
 ┌──────────────▼──────────────┐
 │  DLSS5ForUE5 (community)    │  ← the "DLSS 5" neural rendering effect
 └──────────────┬──────────────┘
                │ needs NGX, which NVIDIA's plugin starts
 ┌──────────────▼──────────────┐
 │  NVIDIA DLSS plugin         │  ← official NVIDIA plugin (DLSS 4.5 / NGX)
 └─────────────────────────────┘
```

You need **all three**. Without NVIDIA's plugin, DLSS5ForUE5 loads but can't render anything.

## 2. Check your PC

- Windows 10 or 11, 64-bit
- A recent **NVIDIA GeForce RTX** GPU. DLSS5ForUE5 doesn't publish a minimum. Its known test reports are on RTX 50
  series cards, so older RTX cards may or may not work
- An up-to-date **NVIDIA driver** (GeForce Game Ready or Studio)
- **Unreal Engine 5.8**, installed from the Epic Games Launcher
- Your project must use **DirectX 12**. Check Project Settings → Platforms → Windows → Default RHI = **DirectX 12**.
  New UE 5.8 projects already use it.

> 💾 **Back up your project first**, or commit it to version control. You'll be adding plugins.

## 3. Download the three parts

| # | What | Where | File for UE 5.8 | Size |
|---|---|---|---|---|
| A | NVIDIA DLSS plugin | https://developer.nvidia.com/rtx/dlss/get-started → section *DLSS 4.5 Plugin for Unreal Engine* → **Download UE 5.8 DLSS Plugin** | `…_UE5.8_DLSS4.5Plugin_v8.9.0.zip` (or newer for 5.8) | ~1.1 GB |
| B | DLSS5ForUE5 | https://github.com/praveenkumarappu/DLSS5ForUE5/releases → latest release → asset for **UE5.8** | `DLSS5ForUE5.v0.6.1.-UE5.8.zip` (or newer) | ~190 MB |
| C | One-Click Toggle | The **Releases** page of this repository | `DLSSToggle_vX.Y_UE5.8.zip` | <1 MB |

⚠️ **Always pick the files made for UE 5.8.** Plugins built for 5.7 or 5.9 won't load in 5.8.

By downloading A and B you accept their owners' licenses. NVIDIA's license is included in its zip
(`Documentation/NVIDIA RTX SDK EULA.pdf`).

## 4. Install NVIDIA DLSS (where to put it)

**Close Unreal Editor first.**

1. Extract zip **A** somewhere temporary, for example `Downloads\NVIDIA_DLSS`.
2. Open its `Plugins` folder. You'll see `DLSS`, `DLSSMoviePipelineSupport`, `NIS`, `Streamline`, `StreamlineCore`,
   `StreamlineDLSSG`, `StreamlineNGXCommon`, and others.
3. Copy these folders:

   | Folder | Needed? | Why |
   |---|---|---|
   | `DLSS` | **Required** | Starts NGX. DLSS5ForUE5 depends on it |
   | `StreamlineNGXCommon` | **Required** | Required dependency of `DLSS` |
   | `DLSSMoviePipelineSupport` | Recommended | DLSS in Movie Render Queue |
   | `Streamline*`, `NIS` | Optional | Frame Generation, Reflex, NIS. Not needed for DLSS 5. DLSS5ForUE5 lists a known Movie Render Queue crash with Streamline features on, so leave them out unless you need them |

### Where to put them: choose one

**Option 1: in your project (recommended)**

```
YourGame/
├─ YourGame.uproject
└─ Plugins/                    ← create this folder if it doesn't exist
   ├─ DLSS/
   ├─ StreamlineNGXCommon/
   └─ DLSSMoviePipelineSupport/
```

- ✅ Affects only this project, and the engine stays untouched
- ✅ Easy to remove or update
- ❌ You repeat it for each project

**Option 2: in the engine (all projects)**

```
C:\Program Files\Epic Games\UE_5.8\Engine\Plugins\Marketplace\
   ├─ DLSS/
   ├─ StreamlineNGXCommon/
   └─ DLSSMoviePipelineSupport/
```

(Use your own UE 5.8 install path. The Launcher shows it under Library → engine version → ▾ → *Show in folder*.
Create `Marketplace` if it doesn't exist.)

- ✅ Available to every UE 5.8 project
- ❌ May need admin rights, and an engine update or *Verify* can remove it
- ❌ **Don't install the same plugin in both places.** Unreal will complain about duplicates.

## 5. Install DLSS5ForUE5

1. Extract zip **B**. It contains a single folder, `DLSS5ForUE5`.
2. Copy that folder into **`YourGame/Plugins/`**, next to the NVIDIA folders:

```
YourGame/Plugins/
├─ DLSS/
├─ DLSS5ForUE5/            ← here
├─ DLSSMoviePipelineSupport/
└─ StreamlineNGXCommon/
```

> DLSS5ForUE5 is **experimental**. Its author says it works in the editor and Movie Render Queue, but not in
> packaged games yet. Read its README and `docs/KNOWN_ISSUES.md`.

## 6. Install the One-Click Toggle

Extract zip **C**. Then use **either** the script **or** the manual steps.

### Option A: installer script

1. Open the extracted folder (the one containing `Install-DLSSToggle.ps1`).
2. Click the address bar, type `powershell` and press Enter. A PowerShell window opens in that folder.
3. Run, with your own `.uproject` path:

   ```powershell
   powershell -ExecutionPolicy Bypass -File .\Install-DLSSToggle.ps1 -Project "D:\Path\YourGame\YourGame.uproject"
   ```

   The script copies `Plugins\DLSSToggle` into your project and adds it to the `.uproject`'s plugin list.
   `-ExecutionPolicy Bypass` applies only to this one command and changes no system setting.

### Option B: manually

1. Copy `Plugins\DLSSToggle` from the zip into `YourGame\Plugins\`.
2. That's all. Unreal enables project plugins automatically. If it asks to enable them at startup, click **Yes**.

Your project should now look like this:

```
YourGame/Plugins/
├─ DLSS/
├─ DLSS5ForUE5/
├─ DLSSMoviePipelineSupport/
├─ DLSSToggle/             ← the toggle
└─ StreamlineNGXCommon/
```

## 7. First launch and using it

### 7.1 Open the project

1. Double-click `YourGame.uproject`.
2. If Unreal asks to **enable** new plugins, click **Yes**. If it asks to **restart**, click **Restart Now**.
3. If it says modules are **missing or built with a different engine version**, see [Troubleshooting](#8-troubleshooting).

Optional check: **Edit → Plugins**, then search for "DLSS". *NVIDIA DLSS*, *DLSS 5 for UE5* and *DLSS 5 One-Click
Toggle* should all be ticked.

### 7.2 Switch it on

| How | Where |
|---|---|
| **Click** the eye button | Level editor main toolbar, right of the Play controls |
| **Press** `Ctrl+Shift+F8` | Anywhere in the level editor |
| **Type** `DLSSToggle.Toggle` | Console (press `` ` ``). Works in Play mode too |
| **Blueprint** `Toggle DLSS` / `Set DLSS Enabled` | For an in-game settings menu |

The eye button turns **blue** when DLSS 5 is on and shows a **crossed-out eye** when it's off. A notification appears
in the bottom-right corner each time. With toolbar labels visible, the button also reads `DLSS 5: ON` / `OFF`.

| ON | OFF |
|---|---|
| ![on](images/toolbar-on.jpg) | ![off](images/toolbar-off.jpg) |

Hover over it to see what it controls and its shortcut:

![tooltip](images/toolbar-tooltip.jpg)

### 7.3 Check that it really renders

The button only says the setting is on. To confirm DLSS 5 is actually processing frames:

1. Turn it **ON** and let the viewport draw for a few seconds.
2. Press `` ` `` and run `DLSS5.Status`.
3. Open **Window → Output Log** and check:

   ```
   NVIDIA DLSS plugin found/enabled: YES / YES
   NR runtime loaded/initialized: YES / YES
   Attempts / successful / failed / resets: 1234 / 1234 / 0 / …
   ```

   ✅ **successful** keeps going up and **failed** stays at 0, so DLSS 5 is working.

### 7.4 Adjust the look: the DLSS 5 for UE5 panel

This is where you tweak how DLSS 5 looks. The panel is part of **DLSS5ForUE5**, not this toggle, and is shown here with
credit to its author, Praveen Kumar. Its options can change between DLSS5ForUE5 versions. The screenshot is from v0.6.1.

**Open it:** **Tools → DLSS 5 for UE5**, or type `DLSS5.Open` in the console. It's a normal editor tab, so you can dock
it next to your viewport and watch the image change as you tweak.

<img src="images/dlss5-settings-panel.png" alt="DLSS 5 for UE5 settings panel (DLSS5ForUE5 v0.6.1)" width="420">

The descriptions below are short, plain-language summaries. For exact behaviour, see DLSS5ForUE5's own documentation.

Changes apply live in the viewport. A good habit is to tweak with DLSS 5 on, then press `Ctrl+Shift+F8` a few times to
compare against the original image.

| Section | Setting | What it does |
|---|---|---|
| **General** | Enable Neural Rendering | The master switch, `r.DLSS5.Enable`. It's the same switch as the toggle button, so either one works |
| | Style | The overall look, for example *Natural* (subtle) or *Cinematic* (stronger, more graded) |
| | NR Preset | A hint passed to the neural rendering model. DLSS5ForUE5's docs say the visible difference between presets may be small |
| **DLSS 5 Pass Count** | Passes | How many times the effect runs per frame (1–4). More passes give a stronger effect but cost much more GPU time |
| **Neural Controls** | Intensity | How strong the effect is overall. 1.0 is the default |
| | Local Tone | Local contrast and tonal shaping |
| | Local Structure | How much fine detail and texture is enhanced |
| | Skin Structure | Detail on skin and faces |
| | Automatic Mask | Lets the effect decide where to apply itself |
| | UI Correction | Keeps on-screen UI from being processed |
| **Scene Guides** | Enable 3D Scene Guides / Feed Scene Guides Into NR | Gives the effect extra scene information (experimental) |
| | Use DLSS Input Depth | Uses the scene's depth so the effect understands distance |
| | Use DLSS-Compatible Motion Vectors | Uses motion data to keep the effect stable while the camera moves |
| | Automatic History Reset | Resets the effect's frame history on camera cuts and big changes |
| **Advanced** | Depth Is Reversed-Z, Motion Scale X/Y, Exposure Reset Ratio, Verbose Diagnostics | Technical options. Leave them at their defaults unless DLSS5ForUE5's docs tell you to change them |
| **Live Diagnostics** | (read-only) | The same information as `DLSS5.Status`. Watch the *successful* count go up |
| **Safe Mode** button | | Switches neural rendering off for this session without changing any saved settings. Use it if something goes wrong |

**Each setting is also a console variable**, for example `r.DLSS5.Intensity` or `r.DLSS5.PassCount`. That means you
can:
- type them in the console to try values quickly,
- keep your favourite look across restarts by adding them under `[ConsoleVariables]` in
  `YourGame/Config/DefaultEngine.ini`, for example:

  ```ini
  [ConsoleVariables]
  r.DLSS5.Style=0
  r.DLSS5.Intensity=1.0
  r.DLSS5.PassCount=1
  ```

  Leave `r.DLSS5.Enable` out of that file and use the toggle for on and off.

The full list of console variables is in DLSS5ForUE5's
[COMMANDS.md](https://github.com/praveenkumarappu/DLSS5ForUE5/blob/main/docs/COMMANDS.md).

The toggle never changes any of these settings. It only switches the effect on and off.

### 7.5 Toggle options

**Edit → Project Settings → Plugins → DLSS 5 Toggle**

| Setting | Default | Meaning |
|---|---|---|
| CVars | `r.DLSS5.Enable` (on 1 / off 0) | What the toggle switches. Add more rows to switch several settings at once |
| Fallback CVars | `r.NGX.DLSS.Enable` | Used only if none of the CVars exist, i.e. DLSS5ForUE5 isn't installed |
| Button Label | `DLSS 5` | Text on the toolbar button |
| Restore Last State On Startup | off | Reopen the editor with DLSS 5 in the state you left it. The state is saved per user, not in the shared project config |

To change the hotkey: **Edit → Editor Preferences → Keyboard Shortcuts**, search "DLSS".

## 8. Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Eye button is **greyed out** (label `DLSS 5: N/A`) | DLSS5ForUE5 not loaded | Check `YourGame/Plugins/DLSS5ForUE5` exists and is enabled in Edit → Plugins, then restart the editor |
| Shortcut does nothing | Another editor command or plugin uses the same keys, or your keyboard layout changes them | **Edit → Editor Preferences → Keyboard Shortcuts**, search "DLSS", and set a different shortcut. Avoid `Ctrl+Alt+…` on layouts with AltGr, and `Alt+Shift` (Windows' language switch) |
| No button at all | Toggle plugin not loaded | Check `YourGame/Plugins/DLSSToggle` exists and is enabled, then restart |
| "Modules are missing or built with a different engine version" | Plugin built for another UE version | Use the files made for **5.8**. For the toggle you can also click *Yes* to rebuild (needs Visual Studio, see §9) |
| `DLSS5.Status` shows `NVIDIA DLSS plugin found/enabled: NO` | NVIDIA plugin missing or disabled | Install `DLSS` **and** `StreamlineNGXCommon` (§4), then restart |
| `NR runtime loaded/initialized: YES / NO` and successful = 0 | Not drawn yet, safe mode, or not DX12 | Let the viewport render for a few seconds. Make sure the RHI is DirectX 12. Toggle off and on |
| DLSS 5 starts **off** after a crash | DLSS5ForUE5 safe-recovery mode (on purpose) | Just turn it on again. It clears after a clean shutdown |
| Crash when rendering with Movie Render Queue | Known Streamline issue (DLSS5ForUE5 known issues) | Remove or disable the Streamline Frame Generation and Reflex plugins |
| Duplicate plugin warning | Same NVIDIA plugin in both engine and project | Keep only one copy (§4) |
| Toggle has no effect in a packaged game | DLSS5ForUE5 doesn't support packaged builds yet | Expected for now. Use it in the editor or Movie Render Queue |

Still stuck? Open an issue on this repository with your UE version, GPU, driver and the `DLSS5.Status` output.
**Don't attach NVIDIA or DLSS5ForUE5 files.** Questions about DLSS5ForUE5 itself belong on
[its own repository](https://github.com/praveenkumarappu/DLSS5ForUE5/issues).

## 9. Building from source (other engine versions)

The release zip has binaries for UE 5.8 only. The source should also build for UE 5.5–5.7, but only 5.8 has been
tested.

**You need:** Visual Studio 2022 (or newer) with the **Game development with C++** workload.

**Easiest way:** put `Plugins/DLSSToggle` from this repository (source only, no `Binaries`) in your project's `Plugins`
folder and open the project. Click **Yes** when Unreal asks to rebuild. A Blueprint-only project works as well.

**Command line**, to build a standalone package:

```powershell
& "C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\RunUAT.bat" BuildPlugin `
  -Plugin="$PWD\Plugins\DLSSToggle\DLSSToggle.uplugin" `
  -Package="$PWD\dist\DLSSToggle" -TargetPlatforms=Win64 -Rocket
```

## 10. Uninstalling

1. Close Unreal Editor.
2. Delete `YourGame/Plugins/DLSSToggle` (and the DLSS plugin folders too, if you want them gone).
3. Open `YourGame.uproject` in a text editor and remove the `DLSSToggle` entry, if there is one.

## 11. Shipping a game? Read this

- This toggle is MIT-licensed. You can use it in any project, commercial or not, as long as you keep the license notice.
- **NVIDIA's DLSS has its own license with obligations for released games.** These include attribution and the
  NVIDIA logo in credits, notifying NVIDIA before a commercial release, and running only on NVIDIA GPUs. Read
  `NVIDIA RTX SDK EULA.pdf` in NVIDIA's download.
- **DLSS5ForUE5 isn't ready for shipping.** Packaged builds aren't supported. Its author also says the NVIDIA neural
  rendering runtime file it uses is not cleared for redistribution.
- Nothing here is legal advice. If in doubt, ask NVIDIA: nvidia-rtx-license-questions@nvidia.com.
