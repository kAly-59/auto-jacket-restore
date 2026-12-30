# Auto Jacket Restore (AJR)

![Auto Jacket Restore — Jason before, during and after wearing body armor](media/ajr-banner.png)

![Version](https://img.shields.io/badge/version-1.2.1-blue)
[![Downloads](https://img.shields.io/github/downloads/kAly-59/auto-jacket-restore/total?color=7057a8)](https://github.com/kAly-59/auto-jacket-restore/releases)
[![Downloads](https://img.shields.io/github/downloads/kAly-59/auto-jacket-restore/total?color=7057a8)](https://github.com/kAly-59/auto-jacket-restore/releases)

A small quality-of-life mod for GTA VI that remembers your jacket when you equip body armor and automatically restores it when you remove the armor. Works for both Jason and Lucia, including your companion when you are together.

Prefer to keep your jacket equipped while wearing body armor? Check out [Armor Over Jacket (AOJ)](https://github.com/kAly-59/armor-over-jacket).

> [!IMPORTANT]
> **AJR and [Armor Over Jacket (AOJ)](https://github.com/kAly-59/armor-over-jacket) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## See it in action
![Lucia equips body armor and her original jacket returns when it is removed](media/lucia-demo.gif)


## Features
- Supports Jason and Lucia, individually or together.
- Automatic companion detection and independent jacket restoration.
- Improved handling of character switching, accessory changes and repeated armor changes.
- Compatible with VISE and Leonida Outfitters jacket.
- Lightweight, standalone Windows x64 DLL.
- No VISE dependency or configuration required.

## Compatibility VISE & Leonida Outfitters
Supports all jacket variants in [VISE](https://github.com/letilav0/VISE) & [Leonidas Outfitters](https://github.com/SirReborn/leonida-outfitters).

## Compatibility
| Target | Status |
| --- | --- |
| Tequila v1.0.0 | Tested in-game |
| VODKA Continued v1.1.3 | 	Expected to work based on earlier AJR tests. Not retested with v1.2.1 |
| LARP More Better (LMB) v0.9.1 | Expected to work based on earlier AJR tests. Not retested with v1.2.1 |
| Darner v2026.12.27.01 | Expected to work based on earlier AJR tests. Not retested with v1.2.1 |
| Other game builds or loaders | Not yet verified |

Using a different loader or game build? If AJR works for you or you would like support for a specific version, please let me know by [opening an issue](https://github.com/kAly-59/auto-jacket-restore/issues).

### Tested hardware
- CPU: AMD Ryzen 5 5600
- GPU: NVIDIA GeForce RTX 5070 (12 GB VRAM)
- OS: Windows 11

This is my test setup, not a minimum requirement. AMD GPUs have not yet been tested by me. Compatibility reports for other hardware are welcome.

## Installation
1. Close the game and its loader.
2. Download [`AutoJacketRestore.dll`](https://github.com/kAly-59/auto-jacket-restore/releases/latest/download/AutoJacketRestore.dll) from the [latest release](https://github.com/kAly-59/auto-jacket-restore/releases/latest).
3. Remove any older AJR DLL, `ArmorOverJacket.dll` from the loader's `mods` directory. Install only one jacket mod.
4. Start the game normally.

Equip armor while wearing a jacket, then remove the armor. AJR will attempt to restore the previous jacket. You do not need to press a key or switch characters when both protagonists are automatically recognized.

To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## Behavior and limitations
AJR restores one eligible outer clothing piece per character. Companion detection uses validated model identities and skips ambiguous candidates. An explicit switch can reacquire an otherwise unrecognized companion. If another jacket is already present, the player or outfit has changed, the clothing record is ambiguous, or the game rejects the operation, AJR skips the restore. A brief transition can take several seconds if the clothing asset needs to load. Outfits with multiple outer pieces may be skipped. Very fast clothing transitions may occur between polling samples.

A log named `AutoJacketRestore.log` is written next to the DLL. If reporting an issue, include the loader version, affected character, steps to reproduce, and the log. Review the log before sharing it.

## Development
- [Build instructions](docs/BUILD.md)
- [Validation and known limits](docs/VALIDATION.md)
- [Changelog](CHANGELOG.md)

## License
AJR source code is released under the [MIT License](LICENSE). Game imagery and third-party material remain the property of their respective rights holders.

## Credits
Thanks to the authors of the [Kerosene](https://kerosene.gg/research/peds/metaped/) used during development.
