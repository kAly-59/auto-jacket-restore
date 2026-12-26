# Changelog

## 1.0.0

- Automatic restoration of a previously worn eligible jacket when body armor is removed.
- Session-long monitoring for both clothing variants.
- Continue waiting for a stable player outfit during loading, without the previous three-minute startup cutoff.
- Keep the 0.5.2 restoration engine, memory checks, buffers and hooks unchanged.
- Single standalone Windows x64 DLL; no VISE dependency or configuration file.
- 58 simulated scenarios, including delayed player initialization and both clothing variants.
- I tested VODKA 0.9.2 during development and confirmed five in-game restorations on VODKA Continued 1.1.0 Stable with the final code under its temporary 1.0.1 test label. The release binary differs only in the displayed version and PE checksum.

## 0.5.2

- Restored eligible outer clothing after armor removal across the game session.
- Verified restoration by observing the original item on the active outfit.
