# Validation

## In-game testing

I tested the v1.1.2 code on LMB v0.9.0 (six player and three companion restorations). Darner v2026.12.25.01 and VODKA Continued v1.1.1 were tested with v1.1.1.

I tested the v1.1.1 code on Darner (seven player and three companion restorations) and VODKA Continued 1.1.1 (five player and three companion restorations). Both ports used the same DLL.

I tested v1.1.0 on VODKA Continued 1.1.1 with Jason and Lucia together, including automatic companion identification and restoration in both directions. The final test session recorded eight verified player restorations and eight verified companion restorations.

I also tested v1.0.0 on VODKA 0.9.2 and VODKA Continued 1.1.0 Stable.

## Automated tests

102 simulated scenarios pass, including automatic companion detection, both body variants, simultaneous armor removal, character switching, ambiguous or unknown models and delayed player initialization, and Darner and LMB signature recognition and rejection. The tests execute the compiled x64 DLL against simulated game memory; they do not launch the game.

## Limitations

- v1.1.1 has not been separately tested in-game on older loaders or other game builds.
- Automatic companion identification is limited to the validated model profiles and bounded entity discovery.
- Restart the game when installing, replacing or removing the DLL; hot unloading is unsupported.
- The current build does not provide Windows x64 exception unwind metadata.
- No FPS or runtime memory benchmarks have been performed.
