![Auto Jacket Restore — Jason before, during and after wearing body armor](media/ajr-banner.png)

<p align="center">
  <img alt="Version" src="https://img.shields.io/badge/version-1.2.2-blue?style=for-the-badge">
  <a href="https://github.com/kAly-59/auto-jacket-restore/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/kAly-59/auto-jacket-restore/total?color=7057a8&amp;style=for-the-badge"></a>
</p>

A small quality-of-life mod for **GTA VI on PC** that remembers your jacket when you equip body armor and automatically restores it when you remove the armor. It works for both Jason and Lucia, including your companion when you are together.

Prefer to keep your jacket equipped while wearing body armor? Check out [Armor Over Jacket (AOJ)](https://github.com/kAly-59/armor-over-jacket).

> [!IMPORTANT]
> **AJR and [Armor Over Jacket (AOJ)](https://github.com/kAly-59/armor-over-jacket) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## See it in action

![Lucia equips body armor and her original jacket returns when it is removed](media/lucia-demo.gif)

## Features

- Supports Jason and Lucia, individually or together.
- Automatic companion detection and independent jacket restoration.
- Improved handling of character switching, accessory changes, and repeated armor changes.
- Compatible with VISE and Leonida Outfitters jackets.
- Lightweight, standalone Windows x64 DLL.
- No VISE dependency or configuration required.

## Mod compatibility: VISE & Leonida Outfitters

Supports all jacket variants in [VISE](https://github.com/letilav0/VISE) and [Leonida Outfitters](https://github.com/SirReborn/leonida-outfitters).

## Optional VISE plugin

If the police are looking for your outfit when you remove body armor, AJR can wait until the clothing alert clears before restoring your jacket. Wanted stars alone won’t delay restoration.

**VISE is optional.** For this feature, install VISE and extract [`AutoJacketRestore-VISE.zip`](https://github.com/kAly-59/auto-jacket-restore/releases/latest/download/AutoJacketRestore-VISE.zip) into your loader’s folder with the game closed. Merge `mods` and `plugins`. The ZIP includes the standalone DLL and `plugins/AJR-ClothingGuard.asi`. Remove the ASI to return to the usual behavior.

## Compatibility

| Target | Status |
| --- | --- |
| Tequila v-2.0.0 | **Tested in-game** |
| VODKA Continued v1.1.5 | **Tested in-game**  |
| LARP More Better (LMB) v0.9.1 | Expected to work based on earlier AJR tests. Not retested with v1.2.1 |
| Darner v2026.12.27.01 | Expected to work based on earlier AJR tests. Not retested with v1.2.1 |
| Other game builds or loaders | Not yet verified |

Using a different loader or game build? Please let me know by [opening an issue](https://github.com/kAly-59/auto-jacket-restore/issues).

## Installation (standalone)
1. Close the game and its loader.
2. Download [`AutoJacketRestore.dll`](https://github.com/kAly-59/auto-jacket-restore/releases/latest/download/AutoJacketRestore.dll) from the [latest release](https://github.com/kAly-59/auto-jacket-restore/releases/latest).
3. Remove any older AJR DLL or `ArmorOverJacket.dll` from the loader's `mods` directory, then place the new DLL there. Install only one jacket mod.
4. Start the game normally.
5. A log named `AutoJacketRestore.log` is written next to the DLL. If reporting an issue, include the loader version, affected character, steps to reproduce, and the log.

## Uninstallation
To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## License
AJR source code is released under the [MIT License](LICENSE).

## Credits
Thanks to the authors of [Kerosene](https://kerosene.gg/research/peds/metaped/), which I used during development.
