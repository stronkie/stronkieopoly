# Stronkie's Opoly - Design Document

**Stronkie Soft, 2026 - Created By Mark Stronks** - version V0.4 (released), 05-12-2026

A Monopoly-style property trading board game for the Amiga 500, set entirely in the Stronkie Universe. It uses the classic mechanics everyone knows. All names, streets, cards, art and text are Stronkie Soft's own: nothing is copied from the original game's board, cards or artwork.

## 1. Target hardware

| | |
|---|---|
| Machine | Amiga 500, 68000 at 7 MHz (no 68020+ code: gcc `-m68000 -mstrict-align`, vasm `-m68000`, checked at build time) |
| ROM / OS | Kickstart 3.1 / Workbench 3.1 (also runs on Kickstart 1.3, AROS, ACA500, WinUAE) |
| Memory | 1 MB chip (8372A Agnus, 512K + 512K trapdoor). The game uses about 143 KB: 47 KB code/data and 96 KB chip (title picture, screen, copper, sprites, samples) |
| Input | Joystick port 2 and/or mouse port 1, keyboard |
| Media | One DD floppy (about 120 KB used of 880 KB, packed), hard disk installer, hard drive zip, WHDLoad |
| Display | PAL lowres 320x256, game screen 5 bitplanes (32 colours, a painted board from tools/gen_board.py; colours 16-31 are shared with the token sprites) + 8 hardware sprites, title screen 5 bitplanes (32 colours) |
| Sound | Paula: 3 channels chiptune (lead square wave, triangle bass, kick/snare/hat drums) + 1 channel sound effects |

## 2. The game

The classic loop. Roll 2 dice and move round the 40-square board. Buy streets, stations and utilities, or auction them. Collect rent. Own a whole colour to double the rent and build houses, then hotels (even building). Draw Chance and Stronkie Chest cards, pay taxes, go to Ghost Trap Jail (3 tries for doubles, pay 50, or a Get Out Free card) and rest on Free Parking. Trade with other players, mortgage, and go bankrupt. The first player to bankrupt everyone else wins.

- **Players:** 1-4 people on one Amiga, plus CPU players. Each seat is HUMAN / CPU EASY / CPU NORMAL / NONE, with at least 2 seats.
- **Tokens:** Fluffy Stronkie, Baseball, RC Car, Ghost, Spaceship, Pinball, Battleship, Snake, Robot, Dice.
- **Money:** Stronkie Coins. Everyone starts with 1500 and gets 200 for passing START.
- **Houses:** red, up to 4, then a green hotel. Even building is on. Houses sell back for half price. The bank has no house limit.
- **Mortgage:** you get 50% of the price, and pay back 50% + 10% to unmortgage. You can't mortgage while the colour has houses. Mortgaged properties stay mortgaged when traded or passed on by bankruptcy.
- **Auctions:** if a player doesn't buy, everyone bids (+10 / +50 / +100 / pass) and the highest bid wins.
- **Trading:** properties without houses, stations, utilities and coins, between any two players.
- **Jail:** 3 doubles in a row, the Busted square or a card sends you there. Inside you get 3 tries to roll doubles, or you pay 50 or use a card. After the 3rd failed try you must pay 50.
- **Bankruptcy:** houses are sold first, then everything goes to the creditor (or back to the bank as free property).
- **Fast Mode:** starting money x1.5 (2250) and no auctions, plus an optional 30-minute timer: when it runs out, the highest net worth wins.
- **Save game** to floppy (`StronkieOpoly.save` next to the program) at the start of a turn. **Pause** with P, the **ESC menu** (resume / save / music / sound / quit to title) and **M / S** switch music and effects.
- **Free demo:** 2 seats, 15 rounds, no save / Fast Mode / timer, and an end page that lists what the full game has.
- **Developer mode:** CTRL+ALT+D on the title screen ("DEV" shows on screen; never F10). In game: F1 = +500 coins, F2 = fixed dice (cycles 1-6, off), F3 = take the free property you stand on, F4 = win now.

## 3. Presentation

- **Title screen:** the Stronkie's Opoly banner (Mark's picture), "PRESS FIRE TO START", then a menu: Start Game, Load Game, Fast Mode, 30 Min Timer, Music, Sound FX, Quit to Workbench. The Stronkie Soft logo, "Created By Mark Stronks, Stronkie Soft", (C) 2026 and the version are always shown.
- **Player setup:** type and token for each of the 4 seats.
- **The painted look (V0.4):** all game graphics are painted by tools/gen_paint.py at 4x (soft light, shadows, wood, paper, metal), scaled to Amiga size and reduced to one 32-colour palette (16 fixed colours for the street groups, players and text, 16 chosen from the art). The code uses colour names from the generated src/palette.h. Text uses a proportional 8 pixel font with lower case.
- **Game screen (V0.3 layout):** three bands.
  - **View (y 0-185):** a "camera" over a strip of big 64x80 street tiles (full name, picture, price, owner band, houses/hotel) that scrolls with the token whose turn it is, under a copper-gradient sky. Tokens are drawn 2x on the lane above the tiles and hop square by square with a shadow. B or the BOARD button switches to the tilted overview of the whole board (tokens as sprites, owner dots, houses), any key returns. Popups (turn menu 60 px, cards / property cards / manage / trade / auction 92 px, winner 178 px) sit over the sky so the tiles stay visible.
  - **Ticker (y 186-195):** a typewriter news line (CPU actions, dice, cards), plus the round or the timer.
  - **HUD (y 196-255):** four 80x60 panels: 2x token face, name, coins that count up/down, type, jail/skip/free cards and a 28-square ownership strip.
- **Animations:** tumbling dice with bounce and shadow, token hops, coins flying (sprite) between players and the bank, houses dropping onto a street, cards flipping over. The view is double-buffered (front/back screen, the copper switches back to the front at line 186 for the HUD); player panels are drawn in the back screen's hidden HUD rows and copied over in one go so they never flash.
- **Speed:** hot routines in 68000 assembly (src/fast.s): line copy and fill with MOVEM, memcpy, the fill_rect core and a masked 3-word "cookie" draw for tokens and dice. The street tiles are stored as one long 2944-pixel strip so a camera frame is one 40-byte copy per line.
- **Tokens:** 2x software tokens in the view and the HUD; hardware sprites in the overview. The mouse pointer is sprite 0, the flying coin sprite 1.
- **Music:** two own chiptunes (an upbeat title theme and a calmer in-game loop), kept low so the effects come through. Effects: dice rattle, steps, coins, buy, pay, jail, card, build, auction, win fanfare.
- **Boot:** the Stronkie Soft boot intro (SSIntro, music "intro numma" by Animal / SAC) plays first on the floppy.

## 4. Code structure (C + 68000 assembly)

The game is written in **C**, compiled with `m68k-linux-gnu-gcc -m68000 -mstrict-align -Os -ffreestanding`, with a small **vasm** layer. It is linked with `ld` into an ELF and turned into an Amiga hunk executable by `tools/elf2hunk.py`, which keeps chip-memory sections as MEMF_CHIP hunks.

| File | What it does |
|---|---|
| `src/crt0.s` | Start-up, AmigaOS call stubs (exec / graphics / dos / ciaa.resource), setjmp/longjmp, 68000 32-bit multiply/divide helpers |
| `src/hw.c/.h` | System takeover (Forbid + own copper lists, OS keeps running for disk access), copper lists, sprites, mouse/joystick/keyboard, frame timing, file save/load, random numbers |
| `src/gfx.c/.h` | Bitplane drawing: rectangles, XOR frames, 8x8 / 2x / 3x5 fonts, token icons, buttons, small printf |
| `src/sound.c/.h` | Chiptune sequencer (3 channels) and sound effect player (channel 4) |
| `src/board.c` | The 40-square board table, board drawing, side panel, token placement |
| `src/game.c` | Rules: turns, dice, moving, buying, rent, cards, jail, auctions, building, mortgages, bankruptcy, winning, timer, dev keys |
| `src/ui.c` | Centre panel: messages, buttons (joystick + mouse + keys), property cards, dice, Manage screen, Trade screen |
| `src/ai.c` | CPU EASY / NORMAL decisions |
| `src/main.c` | Entry (`amain`), title screen, player setup, pause, in-game menu, save/load |
| `src/assets.c/.h` | Generated: fonts, 10 token sprites + pointer, title picture, samples, songs |
| `src/install.s` | Hard disk installer (from the toolkit template) |
| `src/whdload.s` | WHDLoad slave (own stand-in libraries, no Kickstart image needed) |
| `src/link.ld` | Linker script: one base address per hunk |
| `tools/build.sh` | Builds full + demo, 68000 check, hunk exes |
| `tools/gen_assets.py`, `tools/fonts.py` | Asset generator, own 8x8 and 3x5 fonts |
| `tools/elf2hunk.py` | ELF -> Amiga hunk exe (+ symbols for the test harness) |
| `tools/make_release.py` | Packed floppies, hard drive zip, WHDLoad zip |
| `tools/make_print.py` | Manual (A5), box (A3), disk labels (A4) |

### Main loop

```
amain()
  sys_takeover()                      Forbid, LoadView(0), own copper list, keyboard via ciaa.resource
  setjmp(title_jmp)                   "quit to title" lands here
  title_menu()                        press fire -> menu -> setup_players() / load_game()
    new_game() ; game_main()
      draw_board(); draw_panel(); token_place_all(); music_play(1)
      loop
        play_turn(cur)                skip turn? jail phase? -> pre-roll menu (ROLL/MANAGE/TRADE/SAVE)
                                      -> roll_dice -> move_steps -> land() -> doubles: again
                                      -> post-roll menu (END TURN/MANAGE/TRADE); CPU: ai_manage/ai_try_trade
        end when 1 player left / timer up / (demo: 15 rounds)
        next player, round++
      winner_screen()
  sys_shutdown()

wait_frame()   (every frame, called by every waiting loop)
  wait for line 300, poll keyboard, read mouse/joystick, run music ticks
  (CIA TOD keeps the tempo when a frame took longer), move the pointer, timer
```

Everything is blocking and frame-driven: each UI step runs its own small loop around `wait_frame()`. Nothing loads during a turn (the whole game is in memory). Saving gives the machine back for a moment (`sys_release`), writes the file with dos.library and takes over again.

## 5. The board - all 40 squares

Corners: **START** (Stronkie Soft HQ, collect 200) - **Ghost Trap Jail** (Ghost Zappers) - **Spook City Free Parking** - **Busted by the Ghost Zappers** (go to jail). Taxes: **Dev Tycoon Tax** 200 and **Slot Machine Jackpot Tax** 100.

| # | Square | Type | Colour | Price | Rent (base / 1-4 houses / hotel) | House | From |
|---|---|---|---|---|---|---|---|
| 0 | START | Corner |  |  |  |  | Stronkie Soft HQ |
| 1 | Baseball Dugout | Street | Brown | 60 | 2 / 10 / 30 / 90 / 160 / 250 | 50 | Stronkie's Baseball |
| 2 | Stronkie Chest | Stronkie Chest |  |  |  |  |  |
| 3 | RC Pit Lane | Street | Brown | 60 | 4 / 20 / 60 / 180 / 320 / 450 | 50 | Stronkie's RC Cup |
| 4 | Dev Tycoon Tax | Tax |  | pay 200 |  |  | Stronkie Soft Dev Tycoon |
| 5 | RC Cup Circuit Station | Station |  | 200 | 25 / 50 / 100 / 200 |  | Stronkie's RC Cup |
| 6 | Summer Stadium | Street | Light blue | 100 | 6 / 30 / 90 / 270 / 400 / 550 | 50 | Stronkie's Summer Games |
| 7 | Chance | Chance |  |  |  |  |  |
| 8 | Rummy Tiles Cafe | Street | Light blue | 100 | 6 / 30 / 90 / 270 / 400 / 550 | 50 | Stronkie's Rummy Tiles |
| 9 | Tabletop Tavern | Street | Light blue | 120 | 8 / 40 / 100 / 300 / 450 / 600 | 50 | Stronkie's Tabletop Games |
| 10 | Ghost Trap Jail | Corner |  |  |  |  | Ghost Zappers |
| 11 | Ghost Zappers Alley | Street | Pink | 140 | 10 / 50 / 150 / 450 / 625 / 750 | 100 | Ghost Zappers |
| 12 | Ghost Zappers Power Plant | Utility |  | 150 | 4x / 10x dice |  | Ghost Zappers |
| 13 | Spook City Haunted House | Street | Pink | 140 | 10 / 50 / 150 / 450 / 625 / 750 | 100 | Ghost Zappers: Spook City |
| 14 | Pinball Palace | Street | Pink | 160 | 12 / 60 / 180 / 500 / 700 / 900 | 100 | Stronkie's Pinball |
| 15 | Space Trader Shuttle Port | Station |  | 200 | 25 / 50 / 100 / 200 |  | Stronkie's Space Trader |
| 16 | Snake Garden | Street | Orange | 180 | 14 / 70 / 200 / 550 / 750 / 950 | 100 | Stronkie's Snake |
| 17 | Stronkie Chest | Stronkie Chest |  |  |  |  |  |
| 18 | Pipe Panic Alley | Street | Orange | 180 | 14 / 70 / 200 / 550 / 750 / 950 | 100 | Stronkie's Pipe Panic |
| 19 | Robot Factory | Street | Orange | 200 | 16 / 80 / 220 / 600 / 800 / 1000 | 100 | Stronkie's Robot |
| 20 | Spook City Free Parking | Corner |  |  |  |  | Ghost Zappers: Spook City |
| 21 | Battleship Harbour | Street | Red | 220 | 18 / 90 / 250 / 700 / 875 / 1050 | 150 | Stronkie's Battleships |
| 22 | Chance | Chance |  |  |  |  |  |
| 23 | Slot Machine Casino | Street | Red | 220 | 18 / 90 / 250 / 700 / 875 / 1050 | 150 | Stronkie's Slot Machine |
| 24 | Spook City Tower | Street | Red | 240 | 20 / 100 / 300 / 750 / 925 / 1100 | 150 | Ghost Zappers: Spook City |
| 25 | Time Arcade Express | Station |  | 200 | 25 / 50 / 100 / 200 |  | Stronkie: Time Arcade |
| 26 | Space Trader Station | Street | Yellow | 260 | 22 / 110 / 330 / 800 / 975 / 1150 | 150 | Stronkie's Space Trader |
| 27 | Dev Tycoon Tower | Street | Yellow | 260 | 22 / 110 / 330 / 800 / 975 / 1150 | 150 | Stronkie Soft Dev Tycoon |
| 28 | Pipe Panic Water Works | Utility |  | 150 | 4x / 10x dice |  | Stronkie's Pipe Panic |
| 29 | Time Arcade | Street | Yellow | 280 | 24 / 120 / 360 / 850 / 1025 / 1200 | 150 | Stronkie: Time Arcade |
| 30 | Busted by the Ghost Zappers | Corner |  |  |  |  | Ghost Zappers |
| 31 | World of Stronkie Castle | Street | Green | 300 | 26 / 130 / 390 / 900 / 1100 / 1275 | 200 | The World of Stronkie |
| 32 | Summer Games Arena | Street | Green | 300 | 26 / 130 / 390 / 900 / 1100 / 1275 | 200 | Stronkie's Summer Games |
| 33 | Stronkie Chest | Stronkie Chest |  |  |  |  |  |
| 34 | Stronkie Soft HQ | Street | Green | 320 | 28 / 150 / 450 / 1000 / 1200 / 1400 | 200 | Stronkie Soft HQ |
| 35 | Battleship Ferry | Station |  | 200 | 25 / 50 / 100 / 200 |  | Stronkie's Battleships |
| 36 | Chance | Chance |  |  |  |  |  |
| 37 | Stronkie Universe Plaza | Street | Dark blue | 350 | 35 / 175 / 500 / 1100 / 1300 / 1500 | 200 | The Stronkie Universe |
| 38 | Slot Machine Jackpot Tax | Tax |  | pay 100 |  |  | Stronkie's Slot Machine |
| 39 | Champion's Row | Street | Dark blue | 400 | 50 / 200 / 600 / 1400 / 1700 / 2000 | 200 | All Stronkie Soft games |

## 6. The cards

### Chance (16)

| # | Card | Effect |
|---|---|---|
| 1 | Your RC car wins the RC Cup! Collect 150 coins. | collect 150 |
| 2 | Ghost Zappers called you! Your house is haunted. Pay 50 coins. | pay 50 to the bank |
| 3 | You found a bug in Dev Tycoon! Collect 100 coins. | collect 100 |
| 4 | Your Snake grew too long! Go back 3 spaces. | back 3 squares |
| 5 | Space Trader deal went wrong! Pay 75 coins. | pay 75 to the bank |
| 6 | Pinball high score! Roll again. | roll again |
| 7 | Pipe Panic! Pay 40 coins per house, 115 per hotel. | pay 40 per house, 115 per hotel |
| 8 | Battleship hit! Go to Ghost Trap Jail. | go to jail |
| 9 | Summer Games gold medal! Advance to Summer Stadium. | move to square 6 (collect 200 when passing START) |
| 10 | Slot Machine JACKPOT! Collect 200 coins. | collect 200 |
| 11 | Robot uprising! Lose a turn. | lose next turn |
| 12 | Time Arcade glitch! Travel back to START, collect 200 coins. | move to square 0 (collect 200 when passing START) |
| 13 | World of Stronkie festival! Every player pays you 25 coins. | every player pays you 25 |
| 14 | Tabletop night! Collect 50 coins. | collect 50 |
| 15 | Baseball home run! Advance to Baseball Dugout. | move to square 1 (collect 200 when passing START) |
| 16 | Get Out of Ghost Trap Jail Free! Keep this card until you need it. | keep: get out of jail free |

### Stronkie Chest (16)

Mark gave cards 1-8; cards 9-16 were added from his other games (Clover Snake, StoneAge, Darts, Rescue Tycoon, Superpipes, Wurtel, Blocks, Ghost Zappers).

| # | Card | Effect |
|---|---|---|
| 1 | Stronkie Soft birthday! Collect 100 coins. | collect 100 |
| 2 | You helped polish a game in the December 2026 update! Collect 50 coins. | collect 50 |
| 3 | Your beta testers found 10 bugs. Pay 25 coins for coffee. | pay 25 to the bank |
| 4 | New PC port released! Collect 150 coins. | collect 150 |
| 5 | Amiga 500 disk error! Pay 60 coins. | pay 60 to the bank |
| 6 | Voted Best Dev in the Stronkie Universe. Collect 75 coins. | collect 75 |
| 7 | Repair your Pinball machine. Pay 30 coins. | pay 30 to the bank |
| 8 | Get Out of Ghost Trap Jail Free! Keep this card until you need it. | keep: get out of jail free |
| 9 | Clover Snake speedrun record! Collect 100 coins. | collect 100 |
| 10 | Your StoneAge yo-yo snapped. Pay 20 coins for a new string. | pay 20 to the bank |
| 11 | Darts tournament bullseye! Collect 10 coins from every player. | every player pays you 10 |
| 12 | Rescue Tycoon sent an ambulance. Pay the hospital 100 coins. | pay 100 to the bank |
| 13 | Superpipes leak! Pay 25 coins per house, 100 per hotel. | pay 25 per house, 100 per hotel |
| 14 | Wurtel's magic wand zaps you to START. Collect 200 coins. | move to square 0 (collect 200 when passing START) |
| 15 | Stronkie's Blocks: four lines at once! Collect 25 coins. | collect 25 |
| 16 | Busted by the Ghost Zappers! Go to Ghost Trap Jail. | go to jail |
## 7. CPU players (src/ai.c)

**Value of a property to a player:** the price, x2.5 if it completes a set, x1.5 if the player already owns part of that colour (or other stations/utilities), and x1.6 if it blocks another player who owns all but this one.

**Cash reserve:** EASY keeps 60. NORMAL keeps 120 + half the highest rent an opponent can charge right now, up to 450.

| Decision | EASY | NORMAL |
|---|---|---|
| Buy | if 40 coins are left, 80% of the time | completes a set: buys if 20 coins are left; part of a set: 70 left; otherwise keeps the reserve |
| Auction bid limit | 80% of the price + 0-30 | max(110% of the price, its value), always keeping 80 coins |
| Jail | pays if it has more than 220 | pays early (more than 6 properties still at the bank), stays in late |
| Build | evenly, best sets first (orange, red, pink...), keeps 2x the reserve, sometimes stops | evenly on the best sets while the reserve allows |
| Unmortgage | sets first, when cash > reserve + cost + 100 | same |
| Raise money | 1) mortgage properties outside complete sets, cheapest first; 2) sell houses evenly; 3) mortgage the rest; else bankrupt | same |
| Accept trade | gain + random(0-60) >= loss (+150 for each set the other player completes) | gain >= loss x1.1 + 20 (+400 for each set completed) and at least 50 coins left |
| Offer trade | never | every 3+ rounds (1 in 3 chance): offers cash (about 2x the price) for the last street of a set it almost owns |

## 8. Disk and memory budget

| | Size |
|---|---|
| SOpoly (unpacked) | 410 KB file, 578 KB in memory (V0.3: tiles, pictures, overview) |
| SOpoly (packed, floppy) | 103 KB, unpacks in about 1.7 s on a 7 MHz 68000 |
| SSIntro (packed) | 11 KB |
| Install + icons + ReadMe | about 8 KB |
| Free on the floppy | about 707 KB |
| Chip RAM | about 160 KB chip hunks (2 screens + title); the whole program needs about 580 KB, fine in 1 MB chip. WHDLoad BaseMem 768 KB |

## 9. Test plan

| # | Test | How | Status V0.1 |
|---|---|---|---|
| 1 | 68000-only code | gcc `-m68000 -mstrict-align`, objdump scan for 020+ opcodes in build.sh; the harness runs a 68000 core and catches odd-address access | passed |
| 2 | Title, menu, setup, start | toolkit harness (amiga.c) scripted with joystick/keys + screenshots | passed |
| 3 | Full CPU-vs-CPU game to the end | harness, 60,000 frames: auctions, cards, jail, building, raising money, bankruptcy, winner screen | passed (102 rounds, 0 errors) |
| 4 | Buy / auction / manage (mortgage) / trade / ESC menu / pause | harness scripts + screenshots | passed |
| 5 | Save + load | harness dos emulation: save at turn start, reload from the title | passed |
| 6 | Packed floppy boots, intro plays, game starts | vAmigaWeb + AROS (emu/test2.py) | passed (full + demo) |
| 7 | WHDLoad slave | harness WHDLoad mode (resload_LoadFile/Relocate), title + game | passed |
| 8 | Real A500 (KS 3.1, 1 MB chip), ACA500, WinUAE: joystick + mouse, sound balance, save to floppy, HD installer, WHDLoad on the CF card | Mark | to do |
| 9 | 4 human players hot-seat, trading between humans | Mark / testers | to do |
| 10 | Fast Mode + 30-minute timer ends the game correctly | harness / Mark | to do |
| 11 | Demo: 2 seats only, stops after 15 rounds with the full-game page | Mark | to do |

## 10. Files of a release

`StronkieOpoly_V0.1.adf` (full, with intro and installer), `StronkieOpoly_Demo.adf`, `StronkieOpoly_V0.1_harddrive.zip`, `StronkieOpoly_V0.1_WHDLoad.zip`, `StronkieOpoly_Manual.pdf`, `StronkieOpoly_Box.pdf`, `StronkieOpoly_DiskLabels.pdf`.
