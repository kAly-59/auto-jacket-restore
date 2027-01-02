# Changelog

## 1.2.2 — Jacket restoration during police searches

Putting your jacket back on could make the police stop recognizing your outfit. With the optional VISE plugin, AJR now waits until the clothing alert clears, then puts your jacket back on automatically. Wanted stars alone won’t delay it.

**VISE is optional.** The standalone DLL restores your jacket as usual when you remove body armor.

### Installation

Close the game and choose **one** download.

- **Standalone** — Replace the AJR DLL in your loader’s `mods` folder with `AutoJacketRestore.dll`.
- **With VISE installed** — Extract `AutoJacketRestore-VISE.zip` into your loader’s folder, merging `mods` and `plugins`. The ZIP already includes the DLL.

## 1.2.1 — Improved restoration reliability

- Improved jacket restoration when adding, removing or changing accessories and equipment.
- Fixed jacket memory loss during interrupted armor changes.

**Installation:** Replace your existing `AutoJacketRestore.dll` and restart the game.

## 1.2.0 — Compatibility and reliability

- Added Tequila support.
- Improved jacket restoration during accessory changes, rapid armor changes and character switching, including companion restoration.
- Tested in-game on VODKA Continued v1.1.3, LMB v0.9.1 and Tequila v0.8.1.

**Installation:** Replace any older AJR DLL in your loader's `mods` folder with `AutoJacketRestore.dll`, then restart the game.

## 1.1.2 — LMB support

- Added LARP More Better (LMB) compatibility with automatic runtime profile recognition.
- Same standalone DLL for LMB, Darner and VODKA Continued, with no extra configuration.
- Tested in-game on LMB v0.9.0.

**Installation:** Replace any older AJR DLL in your loader's `mods` folder with `AutoJacketRestore.dll`, then restart the game.

## 1.1.1 — Darner compatibility

- Added Darner support through automatic runtime signature recognition, using the same standalone DLL.
- Kept the existing VODKA restoration logic and all safety checks.
- Tested in-game on Darner and VODKA Continued 1.1.1 with both protagonists and companion restoration.
- 88 automated test scenarios passing.

## 1.1.0 — Companion support

- Added automatic companion detection and independent restoration for Jason and Lucia.
- Handles simultaneous and staggered armor removal without mixing the characters' outfits.
- Revalidates character identity before restoration and skips ambiguous candidates.
- Improved startup signature validation after the player outfit becomes available.
- Tested in-game on VODKA Continued 1.1.1: both characters, including automatic detection without switching.
- 76 automated test scenarios passing.

## 1.0.0 — First public release

- Standalone Windows x64 DLL with no VISE dependency or configuration file.
- Automatic jacket restoration for Jason and Lucia, with session-long monitoring.
- Improved startup handling when the player outfit takes longer to initialize.
- Tested in-game on VODKA 0.9.2 and VODKA Continued 1.1.0 Stable.
- 58 automated test scenarios passing.

## Development history

The following versions were development builds, not public releases.

### 0.5.2

- Extended outfit monitoring from a five-minute test window to the entire game session.

### 0.5.1

- Enabled repeated jacket restoration cycles.
- Reset restoration state between attempts and cancelled stale requests after player or armor changes.

### 0.5.0

- Introduced the first guarded automatic jacket restoration attempt.
- Added clothing asset requests and verification that the original jacket was worn again.

### 0.4.1

- Added engine-side clothing asset residency checks before restoration.

### 0.4.0

- Added experimental script-context dispatch and engine-side clothing key verification.
- No outfit modifications in this stage.

### 0.3.9

- Investigated safe restoration dispatch and verified target function signatures.

### 0.3.8

- Completed read-only eligibility checks, including excluded clothing items.

### 0.3.7

- Introduced restoration preflight checks to skip ambiguous or changed outfits.

### 0.3.6

- Added clothing item and pack verification.

### 0.3.5

- Investigated clothing database and key validation paths.

### 0.3.4

- Added player body information and body-specific clothing key candidates.

### 0.3.3

- Identified candidate clothing key and equipment routines.

### 0.3.2

- Improved clothing record identification and rejected unstable records.

### 0.3.1

- Investigated recovery of clothing keys from outfit records.

### 0.3.0

- Introduced read-only outfit and armor detection, jacket tracking and player-change resets.

### 0.2.0

- Added read-only game image and signature compatibility checks.

### 0.1.0

- Initial standalone DLL loader probe and logging.
