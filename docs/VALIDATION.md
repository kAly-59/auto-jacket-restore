# Validation

## Live evidence

The owner confirmed that the final code works in game, using the temporary 1.0.1 test label. The log provided on 2026-12-26 contains five `RESTORE: VERIFIED_WORN` lines, five player-change resets, successful bridge installation, and successful outfit initialization. Three screenshots illustrate Jason wearing a jacket and body armor. A separate owner-provided gameplay recording shows Lucia wearing a jacket, equipping body armor, removing it, and wearing the original jacket again around 9 seconds. The README demo is a shortened, silent excerpt of that recording, in chronological order with no rearranged frames. The clip does not identify the loader version or exact DLL build.

The body field is reported as gender 0 throughout. The supplied log includes a hardcoded VODKA 0.9.2 target string and does not independently identify the loader in use. VODKA Continued 1.1.0 Stable remains a target pending separate confirmation.

The final 1.0.0 DLL was compared byte for byte with the tested 1.0.1 DLL. Exactly two bytes differ (the final character of the version string and one PE checksum byte). All executable code and data besides that string are identical. The previous unsuccessful 1.0.0 candidate is superseded.

## Automated coverage

58 simulated cases pass, including the 55 baseline tests, full female-body restoration, switching male/female/male, and delayed startup after 200 seconds. The mock loader exercises the produced x64 binary under synthetic game memory and stubbed Win32 calls. PE validation checks AMD64, ASLR, DEP, high-entropy VA, relocations and KERNEL32-only imports.

The mocks cannot prove live loader compatibility, engine argument semantics, mod interoperability, performance or behavior under real game concurrency. No FPS or runtime memory benchmarks were run.

## Additional live validation

- [ ] VODKA 0.9.2 and VODKA Continued 1.1.0 Stable separately.
- [ ] Repeat live validation with two different jackets on each character (one complete Lucia cycle is already shown in the owner’s recording).
- [ ] Switch characters while armored and unarmored.
- [ ] Long sessions, save reloads, missions, coexistence with other clothing mods.
- [ ] Compare CPU and frame pacing with and without AJR.

## Residual limitations

The mod relies on private game layouts, guarded vtable redirections and reverse-engineered function signatures. The loader's exact version is not detected by the mod. Engine calls must be made from an active script context and do not have a general exception recovery mechanism. The existing build lacks Windows exception unwind metadata. Hooks remain installed and the DLL pins itself for the session, so hot unloading is unsupported. The polling interval, six-request cap and single-piece restore policy remain unchanged.

