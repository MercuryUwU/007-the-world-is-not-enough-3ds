# 007 The World Is Not Enough for 3DS

> **Version 0.8.** Tested on a New 3DS.

The N64 game, recompiled to run directly on the New 3DS. It is not an emulator. There was no decompilation or PC port to start from, so the game was recompiled from scratch.

![cover](images/cover.png)

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 0.8 (.zip)](downloads/TWINE-3DS-v0.8.zip): `.cia` for FBI and `.3dsx` for the Homebrew Launcher.

**No ROM is included.** You need your own copy: 007 The World Is Not Enough (Europe) (En,Fr,De), 32 MB, game code NO7P, md5 `34ab1dea3111a233a8b5c5679de22e83`. No other region works.

## Install

Your New 3DS, New 3DS XL or New 2DS XL needs custom firmware (Luma3DS).
1. Unzip the download.
2. Put your ROM (any file name) in `/3ds/007TWINE/` (or `/roms/n64/`) on the SD card.
3. Install `007TWINE3DS.cia` with FBI, or start `TWINE3DS.3dsx` from the Homebrew Launcher.

## New in 0.8

- Fixed the choppy, slow sound: the game now makes as much sound as the console plays.
- The picture is back to the 0.4 look (the 0.6 stretch is undone).
- Bottom screen with save, load, sound and settings buttons.

## Controls

| 3DS | Game |
|---|---|
| Circle Pad | Analog stick |
| D-Pad | D-Pad |
| A / B | A / B |
| L / R | Z / R |
| START | Start |
| X / Y / ZL / ZR | C buttons |
| SELECT | Settings menu |

Bottom screen: Quick save, Quick load, Slot 1-3, Sound, Frames (Smooth adds in-between pictures), the screen lights, All options, and Quit game (asks first).

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version, `/3ds/007TWINE/log.txt` and a photo of the screen.

## Build it yourself

See [source/BUILD.txt](source/BUILD.txt). It needs your own ROM. Code made from the ROM is not in this repository.

## More 3DS ports

- [Beetle Adventure Racing! (N64)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds)
- [Ogre Battle 64: Person of Lordly Caliber (N64)](https://github.com/MercuryUwU/ogre-battle-64-3ds)
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- [Hybrid Heaven (N64)](https://github.com/MercuryUwU/hybrid-heaven-3ds)
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- **007 The World Is Not Enough (N64)** ⬅ this repo
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Metroid Zero Mission (GBA)](https://github.com/MercuryUwU/metroid-zero-mission-3ds)
- [Metroid Fusion (GBA)](https://github.com/MercuryUwU/metroid-fusion-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- [N64Recomp](https://github.com/N64Recomp/N64Recomp) (MIT) and [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) (GPL-3.0) by Wiseguy and contributors
- [rt64-3ds](https://github.com/oneup03/rt64-3ds) by oneup03 (MIT), based on [RT64](https://github.com/rt64/rt64)
- OpenDSP, [devkitPro](https://github.com/devkitPro), libctru and citro3d
- Icon and banner: original artwork made for this project

License: GPL-3.0 (see LICENSE), following N64ModernRuntime. Other licenses are in [licenses](licenses).

007 The World Is Not Enough is a trademark of its owners. This is a free fan project, not made, approved or supported by the game's publishers. Please don't ask for ROMs or share them.
