# Validation

## In-game testing

I tested AJR in-game on both supported loaders:

- VODKA 0.9.2
- VODKA Continued 1.1.0 Stable

The mod supports Jason and Lucia. The gameplay demonstration features a complete jacket restoration with Lucia.

## Automated tests

58 simulated scenarios pass, including jacket restoration for both body variants, character switching and delayed player initialization. The tests execute the compiled x64 DLL against simulated game memory; they do not launch the game.

## Limitations

- Other game builds and mod combinations are not verified.
- Restart the game when installing, replacing or removing the DLL; hot unloading is unsupported.
- The current build does not provide Windows x64 exception unwind metadata.
- No FPS or runtime memory benchmarks have been performed.
