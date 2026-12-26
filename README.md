# Auto Jacket Restore (AJR)

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-555)
![Dependencies](https://img.shields.io/badge/VISE-not%20required-success)
![Tests](https://img.shields.io/badge/mock%20tests-58%2F58-success)

A small quality-of-life mod for GTA VI that remembers your jacket when you equip body armor and automatically restores it when you remove the armor.

## See it in action

![Lucia equips body armor and her original jacket returns when it is removed](media/lucia-demo.gif)

*Gameplay demonstration I recorded with Lucia: the jacket returns automatically after removing body armor.*

[Watch the MP4 (HD)](media/lucia-demo.mp4)

Jason screenshots: [Jacket](screenshots/jason-jacket-1.webp) · [Body armor](screenshots/jason-body-armor.webp) · [Jacket](screenshots/jason-jacket-2.webp)

## Features

- Automatic restoration of a previously worn jacket.
- Support for masculine and feminine clothing data, including player changes.
- Session-long monitoring with a 500 ms polling interval.
- Guarded restoration through the game's script context, with engine and outfit validation.
- Single DLL installation. No VISE, additional mod dependency, or configuration file.

## Compatibility

| Target | Status |
| --- | --- |
| VODKA Continued 1.1.0 Stable | **Tested in-game.** I used this loader for all of my latest tests. The tested 1.0.1 development build differs from the release only in its displayed version and PE checksum. |
| VODKA 0.9.2 | Targeted; separate in-game validation of the final code on this loader has not been established. |
| Jason and Lucia | Both clothing paths pass simulated restoration and switching tests. I recorded a complete restoration with Lucia and included screenshots of Jason with his jacket and body armor. |
| Other game builds or loaders | Unsupported until verified. |

AJR checks the game image and expected code signatures before installing its hooks. If the required layout differs, restoration is disabled. A matching signature is necessary to operate safely and does not guarantee compatibility with every loader or mod combination.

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

AJR is an unofficial community mod and uses the existing game's clothing system. There is no network access, installer, or bundled game asset. The project is intended for compatible local gameplay environments.

## License

AJR source code is released under the [MIT License](LICENSE). Game imagery and third-party material remain the property of their respective rights holders.

## Credits

Thanks to the VODKA and VODKA Continued communities and the authors of the [MetaPed research notes](https://kerosene.gg/research/peds/metaped/) used during development.
