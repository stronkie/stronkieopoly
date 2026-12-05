# Stronkie's Opoly (Amiga 500)

Created By Mark Stronks, Stronkie Soft (c) 2026

A Monopoly-style property trading board game set entirely in the Stronkie Universe: every street, station and card comes from a Stronkie Soft game. It has 1-4 players (human or CPU Easy/Normal), auctions, trading, mortgages, houses and hotels, Ghost Trap Jail, bankruptcy, Fast Mode with a 30-minute timer and save to floppy. It works with joystick or mouse and has chiptune music.

- Target: Amiga 500, 68000, Kickstart 3.1 / Workbench 3.1, 1 MB chip RAM
- Language: C (gcc `-m68000`) + vasm 68000 assembly, see `DESIGN.md`
- Status: **V0.4 - released** (itch: full game 2 euro with hard drive + WHDLoad, free demo + print kit)

## Files

| File | |
|---|---|
| `release/StronkieOpoly_V0.3.adf` | full game floppy (boot intro, hard disk installer) |
| `release/StronkieOpoly_Demo.adf` | free demo (2 seats, 15 rounds) |
| `release/StronkieOpoly_V0.3_harddrive.zip` | drawer for a hard disk / CF card |
| `release/StronkieOpoly_V0.3_WHDLoad.zip` | WHDLoad version |
| `print/` | manual (A5), box (A3), disk labels (A4) |
| `DESIGN.md` | full design document: rules, board, cards, AI, code structure, test plan |

## Building

```sh
. /path/to/amiga-toolkit/setup.sh          # vasm + packer (stronkie/empty-amiga-game)
apt-get install gcc-m68k-linux-gnu          # the C compiler (only 68000 code is generated)
pip install pyelftools
python3 tools/gen_assets.py $AMIGA_TK art/stronkieopoly_banner.png src
sh tools/build.sh                           # build/SOpoly, build/SOpolyDemo
vasmm68k_mot -m68000 -Fhunkexe -kick1hunks -nosym -o build/Install src/install.s
vasmm68k_mot -m68000 -Fhunkexe -nosym -o build/StronkieOpoly.slave src/whdload.s
python3 tools/make_release.py 0.3           # floppies (no intro), HD zip, WHDLoad zip
python3 $AMIGA_TK/tools/add_intro.py build/StronkieOpoly_V0.3_nointro.adf build/StronkieOpoly_V0.3.adf
python3 tools/make_print.py 0.3
```

## Controls

Joystick: move between buttons, FIRE = press. Mouse: click buttons and board squares. Keys: cursors + RETURN, 1-9, P pause, ESC menu, M music, S sound.
Developer mode: CTRL+ALT+D on the title screen; then F1 +500 coins, F2 fixed dice, F3 take the property you stand on, F4 win now.

## Changelog

### Waiting for the Sunday itch update

#### V0.4 (05-12-2026)
- The painted look: wooden table and room, painted street cards with pictures, painted tokens on coloured stands, wooden player plaques, brass news strip, parchment windows, lacquered buttons, painted tilted board; new proportional font in normal upper/lower case.

### On itch

#### V0.3 (04-12-2026)
- All new look: camera view of big street tiles following the tokens, tilted board overview (B / BOARD), picture cards, tumbling dice, hopping 2x tokens, flying coins, house drop, card flip, news ticker, new player panels (faces, counting coins, ownership strip), copper sky; double-buffered animation and 68000 asm drawing routines; WHDLoad 768 KB. Renamed to Stronkie's Opoly (new sign on the title screen and the board).

#### V0.2 (03-12-2026)
- All new graphics: a 32-colour painted board (wood table, shaded squares, colour bands, a pixel-art icon on every square), new houses, hotels and owner coins, the Stronkie's Opoly sign and a big Fluffy Stronkie in the middle, and shaded buttons, panels, property cards and dice.
- New tool: `tools/gen_board.py` paints the board.

#### V0.1 (03-12-2026)
- First version. Full 40-square board from the Stronkie Universe, 16 Chance and 16 Stronkie Chest cards, and 1-4 players with CPU EASY/NORMAL.
- Rules: auctions, trading, mortgages (+10% to pay off), houses and hotels with even building, jail, bankruptcy.
- Fast Mode (x1.5 money, no auctions) with an optional 30-minute timer, and save/load to floppy.
- Pause, ESC menu, chiptune music + sound effects, and the Stronkie Soft boot intro.
- Hard disk installer, WHDLoad version and print kit.
