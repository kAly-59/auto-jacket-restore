# Auto Jacket Restore (AJR)

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-555)
![Dependencies](https://img.shields.io/badge/VISE-not%20required-success)
![Tests](https://img.shields.io/badge/mock%20tests-58%2F58-success)

A small quality-of-life mod for GTA VI that remembers your jacket when you equip body armor and automatically restores it when you remove the armor.

## See it in action

![Lucia equips body armor and her original jacket returns when it is removed](media/lucia-demo.gif)

*Gameplay demonstration I recorded with Lucia: the jacket returns automatically after removing body armor.*

<details>
<summary>Watch the HD gameplay video</summary>

https://github.com/user-attachments/assets/0f67fbe7-f03a-4b77-88e5-0c138b65a7c0

</details>

## Features

- Automatic restoration of a previously worn jacket.
- Support for masculine and feminine clothing data, including player changes.
- Session-long monitoring with a 500 ms polling interval.
- Guarded restoration through the game's script context, with engine and outfit validation.
- Single DLL installation. No VISE, additional mod dependency, or configuration file.

## Compatibility

| Target | Status |
| --- | --- |
| VODKA Continued 1.1.1 Stable | **Tested in-game** |
| VODKA 0.9.2 | **Tested in-game** |
| Jason and Lucia | Supported |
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
3. Remove any older AJR DLL from the loader's `mods` directory and place the new DLL there.
4. Start the game normally.

Equip armor while wearing a jacket, then remove the armor. AJR will attempt to restore the previous jacket. You do not need to press a key.

To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## Behavior and limitations

AJR restores one eligible outer clothing piece at a time. If another jacket is already present, the player or outfit has changed, the clothing record is ambiguous, or the game rejects the operation, AJR skips the restore. A brief transition can take several seconds if the clothing asset needs to load. Outfits with multiple outer pieces may be skipped. Very fast clothing transitions may occur between polling samples.

A log named `AutoJacketRestore.log` is written next to the DLL. If reporting an issue, include the loader version, affected character, steps to reproduce, and the log. Review the log before sharing it.

## Development

- [Build instructions](docs/BUILD.md)
- [Validation and known limits](docs/VALIDATION.md)
- [Changelog](CHANGELOG.md)

## License

AJR source code is released under the [MIT License](LICENSE). Game imagery and third-party material remain the property of their respective rights holders.

## Credits

Thanks to the VODKA and VODKA Continued communities and the authors of the [MetaPed research notes](https://kerosene.gg/research/peds/metaped/) used during development.
