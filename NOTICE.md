# Notice: unofficial project, trademarks, and third-party software

## Not affiliated

**DLSS 5 One-Click Toggle is an independent, unofficial community project.** It is not made, sponsored,
endorsed, reviewed, or supported by NVIDIA Corporation, Epic Games, Inc., or the author of DLSS5ForUE5.
Do not contact NVIDIA or Epic for support with this project.

## Trademarks

NVIDIA, DLSS, GeForce RTX, and NGX are trademarks and/or registered trademarks of NVIDIA Corporation in the U.S.
and other countries. Unreal and Unreal Engine are trademarks or registered trademarks of Epic Games, Inc.
All other trademarks belong to their respective owners.

These names appear here only to say what this project works with (nominative use). The name "DLSS 5" refers to the
community plugin DLSS5ForUE5. It does not refer to any official NVIDIA product. This project uses no NVIDIA or Epic logos.

## What this repository contains

Only original code and documentation, released under the MIT License (see `LICENSE`):

- `Plugins/DLSSToggle`: an Unreal Engine plugin that reads and sets console variables (`r.DLSS5.Enable`,
  `r.NGX.DLSS.Enable`). It contains **no** NVIDIA code, headers, libraries, or binaries, and does not link to them.
- `Install-DLSSToggle.ps1` and the documentation.

The documentation includes a screenshot of the *DLSS 5 for UE5* settings panel. That panel belongs to
[DLSS5ForUE5](https://github.com/praveenkumarappu/DLSS5ForUE5) by Praveen Kumar (MIT). It is shown only to explain how to
use it, with credit. No code from DLSS5ForUE5 is included.

The MIT License in `LICENSE` covers only the code and documentation in this repository. It does not cover, and grants
no rights to, NVIDIA DLSS, NVIDIA NGX, NVIDIA Streamline, DLSS5ForUE5, Unreal Engine, or any other third-party
software. Those are licensed separately by their owners.

## What this repository does NOT contain (download it yourself)

| Software | Owner / license | Where to get it |
|---|---|---|
| NVIDIA DLSS plugin for Unreal Engine (DLSS, StreamlineNGXCommon, DLSSMoviePipelineSupport, …) | NVIDIA, under the NVIDIA RTX SDK license | https://developer.nvidia.com/rtx/dlss/get-started |
| DLSS5ForUE5 | Praveen Kumar, MIT license for its own source. Includes NVIDIA runtime components under NVIDIA's terms | https://github.com/praveenkumarappu/DLSS5ForUE5 |
| Unreal Engine | Epic Games, under the Unreal Engine EULA | https://www.unrealengine.com |

The NVIDIA RTX SDK license does not allow its files to be distributed as a stand-alone product, so they are
deliberately left out of this repository and its releases. **Please do not open pull requests or issues that attach
NVIDIA binaries, NVIDIA SDK files, or DLSS5ForUE5 release files.** Such contributions will be removed.

When you download those components, you agree to their owners' licenses. Read them, especially if you plan to ship a
game. NVIDIA's license has its own requirements for commercial releases (notification, attribution).

## No warranty

This software is provided "as is", without warranty of any kind (see `LICENSE`). DLSS5ForUE5 is experimental.
Use at your own risk and back up your project before installing any plugin.
