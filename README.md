# DLSS 5 One-Click Toggle for Unreal Engine (unofficial)

Turn **DLSS 5** ([DLSS5ForUE5](https://github.com/praveenkumarappu/DLSS5ForUE5) neural rendering) on and off in
Unreal Engine with **one click**, using a toolbar button, a hotkey, a console command, or a Blueprint node.

> **Unofficial community project.** This project is not affiliated with, endorsed by, or supported by NVIDIA,
> Epic Games, or the author of DLSS5ForUE5. NVIDIA and DLSS are trademarks of NVIDIA Corporation. See
> [NOTICE.md](NOTICE.md).

![status](https://img.shields.io/badge/Unreal%20Engine-5.8-blue) ![platform](https://img.shields.io/badge/platform-Windows%20%7C%20DX12-lightgrey) ![license](https://img.shields.io/badge/license-MIT-green)

## Screenshots

| DLSS 5 **ON** | DLSS 5 **OFF** |
|---|---|
| ![Toolbar button, DLSS 5 on](docs/images/toolbar-on.jpg) | ![Toolbar button, DLSS 5 off](docs/images/toolbar-off.jpg) |

Hover over the button to see what it controls:

![Tooltip of the toggle button](docs/images/toolbar-tooltip.jpg)

### Tweaking the look

To adjust **how** DLSS 5 looks, open **Tools → DLSS 5 for UE5**. It's DLSS5ForUE5's own settings panel, with Style,
Intensity, Local Tone, number of passes, scene guides and live diagnostics. Use the toggle to compare before and
after while you tweak.

<img src="docs/images/settings-workflow-card.png" alt="Shape the look, compare in one click: open Tools → DLSS 5 for UE5, tweak Style, Intensity and Local Tone, press Ctrl+Alt+D to flip before/after, save in DefaultEngine.ini" width="560">

*Panel from [DLSS5ForUE5](https://github.com/praveenkumarappu/DLSS5ForUE5) v0.6.1 by Praveen Kumar. What every setting
does: [guide § 7.4](docs/GUIDE-UE5.8.md#74-adjust-the-look-the-dlss-5-for-ue5-panel).*

## Features

- **Toolbar button** next to Play in the level editor: an eye icon, crossed out when DLSS 5 is off. It shows the text
  `DLSS 5: ON/OFF` when toolbar labels are visible. Each switch shows an on-screen notification
- **Hotkey** `Ctrl+Alt+D`, which you can rebind
- **Console commands**: `DLSSToggle.Toggle`, `DLSSToggle.On`, `DLSSToggle.Off`, `DLSSToggle.Status`. These work in the editor, in Play mode, and in packaged builds
- **Blueprint nodes**: `Toggle DLSS`, `Set DLSS Enabled`, `Is DLSS Enabled`, `Is DLSS Available`
- **Fallback**: if DLSS5ForUE5 isn't installed but NVIDIA DLSS is, the toggle switches regular DLSS instead
- **Configurable**: choose which console variables it switches in Project Settings

## What you need

This repository contains **only the toggle**. You download DLSS itself from its official sources. NVIDIA's license
doesn't allow anyone to redistribute it (see [NOTICE.md](NOTICE.md)).

| Requirement | Get it from |
|---|---|
| Windows 10/11, DirectX 12, NVIDIA RTX GPU, current driver | — |
| Unreal Engine 5.8 | Epic Games Launcher |
| NVIDIA DLSS plugin for UE 5.8 | https://developer.nvidia.com/rtx/dlss/get-started |
| DLSS5ForUE5 for UE 5.8 | https://github.com/praveenkumarappu/DLSS5ForUE5/releases |
| DLSS 5 One-Click Toggle | [Releases](../../releases) of this repository |

## Quick start

1. Close Unreal Editor.
2. Copy NVIDIA's **DLSS** and **StreamlineNGXCommon** plugin folders into `YourProject/Plugins/`.
3. Extract **DLSS5ForUE5** into `YourProject/Plugins/`.
4. Extract this toggle's release zip, then run:
   ```powershell
   powershell -ExecutionPolicy Bypass -File .\Install-DLSSToggle.ps1 -Project "D:\Path\YourGame\YourGame.uproject"
   ```
5. Open the project and click the **eye button** next to Play on the toolbar, or press `Ctrl+Alt+D`.

👉 **Full step-by-step instructions, checks and troubleshooting: [docs/GUIDE-UE5.8.md](docs/GUIDE-UE5.8.md)**

## Building from source

The release zip is prebuilt for UE 5.8. To use it with another engine version, or to build it yourself, follow
[Building from source](docs/GUIDE-UE5.8.md#9-building-from-source-other-engine-versions).

## Contributing

Issues and pull requests are welcome. **Never attach or commit NVIDIA files or DLSS5ForUE5 release files.** See
[NOTICE.md](NOTICE.md).

## License

The code and documentation are under the [MIT](LICENSE) license. Third-party software keeps its own licenses.
