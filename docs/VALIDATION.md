# Validation

## In-game testing

I tested the 1.2.0 restoration logic on VODKA Continued v1.1.3, LMB v0.9.1 and Tequila v0.8.1. The accompanying logs recorded 10 player and 5 companion outfit confirmations. Outfit observations confirm clothing data, not visual rendering. Darner remains supported and was tested with v1.1.1, but was not retested for v1.2.0.

## Automated tests

403 simulated scenarios cover both body variants, companion restoration, armor cycles, character switching, accessory changes and runtime recognition. Simulated tests do not launch the game.

## Limitations

- Restart the game when installing, replacing or removing the DLL.
- No FPS or runtime memory benchmarks have been performed.
