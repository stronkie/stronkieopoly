Stronkie's Opoly  V0.4  (released)
Created By Mark Stronks, Stronkie Soft (c) 2026

The classic property trading board game, set entirely in the Stronkie
Universe: every street, station and card comes from a Stronkie Soft game.
Roll the dice, buy streets, build houses and hotels, collect rent, draw
Chance and Stronkie Chest cards, trade, auction and mortgage - the last
player who is not bankrupt wins.

REQUIREMENTS
  Amiga 500, 68000, Kickstart 3.1 / Workbench 3.1, 1 MB chip RAM
  (512K + 512K trapdoor). Also runs on Kickstart 1.3 and with an ACA500.
  Joystick in port 2 and/or mouse in port 1.

STARTING
  Floppy: boot the disk (the Stronkie Soft intro plays first).
  Hard disk / CF card: double-click "Install" on the disk, or unpack the
  hard drive zip; WHDLoad: unpack the WHDLoad zip (needs WHDLoad).

PLAYERS
  1-4 players: every seat can be HUMAN, CPU EASY, CPU NORMAL or NONE
  (at least 2 seats). Pick a token for each: Fluffy Stronkie, Baseball,
  RC Car, Ghost, Spaceship, Pinball, Battleship, Snake, Robot or Dice.

CONTROLS
  Joystick: left/right/up/down = move between the buttons, FIRE = press
  Mouse: point and click on a button, or click a street in the view to
         see its card
  B or the BOARD button: look at the whole (tilted) board, any key/fire
         to go back
  Keys: cursor keys + RETURN/SPACE, 1-9 = press button 1-9
        P = pause       ESC = menu (resume, save, music, sound, quit to title)
        M = music on/off   S = sound effects on/off

THE RULES
  - Everyone starts with 1500 Stronkie Coins (Fast Mode: 2250).
  - Pass or land on START (Stronkie Soft HQ): collect 200.
  - Land on a free street, station or utility: BUY it or put it up for
    AUCTION (every player can bid; in Fast Mode there are no auctions).
  - Own every street of a colour: the rent doubles and you can build.
    Build evenly: at most one house difference within a colour. 4 houses,
    then a hotel. Houses sell back for half price.
  - Mortgage: get half the price; no rent while mortgaged; to pay it off
    you pay the mortgage + 10%. A colour with houses can't be mortgaged.
  - Stations: 25/50/100/200 rent for 1-4 owned. Utilities: 4x the dice
    (one owned) or 10x the dice (both owned).
  - Three doubles in a row, "Busted by the Ghost Zappers" or a card: go to
    Ghost Trap Jail. Get out: pay 50, use a Get Out Free card, or roll
    doubles (3 tries, then you must pay 50).
  - Can't pay? Sell houses and mortgage. Still not enough: bankrupt. Your
    things go to the player you owed (or back to the bank).
  - Trade with any player: streets without houses, stations, utilities
    and coins. CPU players think about every offer - and make their own.
  - Fast Mode: 1.5x starting money, no auctions. 30 MIN TIMER (title
    menu): when the time is up, the richest player (net worth) wins.

SAVE GAME
  At the start of your turn: SAVE button, or ESC - SAVE GAME. The game is
  saved as "StronkieOpoly.save" next to the program (floppy: the disk must
  not be write protected). LOAD GAME on the title screen.

FREE DEMO
  The demo has 2 seats (you against one CPU or a friend), stops after 15
  rounds, and has no save, Fast Mode or timer. The full game has it all.

TESTERS WANTED
  Found a bug or have an idea? Tell me in the comments on the itch.io page
  or on the Stronkie Soft Discord. Testers who agree are named in the
  credits.

THE SCREEN
  Top: the camera follows the tokens along big street tiles (full name,
  picture, price, owner band, houses). Middle: the ticker line with the
  latest news, the round or the timer. Bottom: one panel per player with
  face, coins (they count up and down), and 28 little squares showing
  which streets, stations and utilities they own.
  Manage screen buttons: < > BUILD SELL MORT (mortgage) REPAY (pay off the
  mortgage) DONE.

CHANGELOG
  V0.4 (05-12-2026) - the painted look: the board lies on a wooden table in
                      a room, every street is a painted card with its own
                      picture, painted tokens on coloured stands, wooden
                      player plaques with medallions, a brass news strip,
                      parchment windows with lacquered buttons, a painted
                      tilted board, and a new easy-to-read font in normal
                      upper and lower case (no more capitals everywhere).
  V0.3 (04-12-2026) - all new look: a camera view of big street tiles
                      that follows the tokens, a tilted board overview
                      (B key / BOARD button), a picture card for every
                      street, tumbling dice, 2x tokens that hop with a
                      shadow, flying coins, houses that drop onto the
                      street, cards that flip over, a news ticker instead
                      of message boxes for the CPU players, new player
                      panels with faces, counting coins and an ownership
                      strip, a copper sky. Double-buffered animation and
                      new 68000 assembly drawing routines for speed.
                      WHDLoad now uses 768 KB chip memory.
                      The game is now called Stronkie's Opoly (new
                      sign on the title screen and the board).
  V0.2 (03-12-2026) - all new graphics: a 32-colour painted board with a
                      wood table, shaded squares and colour bands, a
                      pixel-art icon on every square, new houses, hotels
                      and owner coins, the Stronkie's Opoly sign and a big
                      Fluffy Stronkie in the middle, shaded buttons,
                      panels, property cards and dice.
  V0.1 (03-12-2026) - first version: full board (40 squares from the
                      Stronkie Universe), 16 Chance + 16 Stronkie Chest
                      cards, 1-4 players, CPU EASY/NORMAL, auctions,
                      trading, mortgages, houses/hotels with even
                      building, jail, bankruptcy, Fast Mode + 30 minute
                      timer, save/load, pause, chiptune music + effects,
                      Stronkie Soft boot intro, WHDLoad + hard disk installer.
