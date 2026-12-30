# Validation

## In-game testing

I tested the 1.2.0 restoration logic on VODKA Continued v1.1.3, LMB v0.9.1 and Tequila v0.8.1. The accompanying logs recorded 10 player and 5 companion outfit confirmations. Outfit observations confirm clothing data, not visual rendering. Darner remains supported and was tested with v1.1.1, but was not retested for v1.2.0.

During 1.2.1 development, I tested the restoration logic in-game, including accessory changes, interrupted armor cycles and quest outfits. A brief interrupted restore recovered on a subsequent armor cycle. A quest-provided jacket may be remembered until the original outfit is re-equipped. The release uses the tested alpha.2 logic with only a version-label change. Separate final-loader and visual validation for all combinations has not been performed.

## Automated tests

859 simulated scenarios and 148 direct wardrobe checks (1,007 total) cover both body variants, companion restoration, armor cycles, character switching, accessory changes and runtime recognition. Simulated tests do not launch the game.

## Limitations

- Restart the game when installing, replacing or removing the DLL.
- No FPS or runtime memory benchmarks have been performed.
