#!/usr/bin/env python3
"""make_print.py - STRONKIE-OPOLY print kit:
  print/StronkieOpoly_Manual.pdf     A5 booklet (print as booklet, fold, staple)
  print/StronkieOpoly_Box.pdf        A3 fold-up box (cut, fold, glue)
  print/StronkieOpoly_DiskLabels.pdf A4 sheet of 3.5" disk labels (full + demo)
Created By Mark Stronks, Stronkie Soft (c) 2026"""
import os, sys, re
from reportlab.lib.pagesizes import A5, A3, A4, landscape
from reportlab.lib.units import mm
from reportlab.lib.colors import HexColor, white, black
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import Paragraph, Frame
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.utils import ImageReader

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TK = os.environ.get('AMIGA_TK', '/home/claude/amiga-toolkit')
VER = sys.argv[1] if len(sys.argv) > 1 else '0.1'
OUT = os.path.join(ROOT, 'print'); os.makedirs(OUT, exist_ok=True)
SH = os.path.join(ROOT, 'screenshots')
BANNER = os.path.join(ROOT, 'art', 'stronkieopoly_banner.png')
LOGO = os.path.join(TK, 'art', 'stronkiesoft_logo.png')
GF = '/usr/share/fonts/truetype/google-fonts/'
pdfmetrics.registerFont(TTFont('Pop', GF + 'Poppins-Regular.ttf'))
pdfmetrics.registerFont(TTFont('PopB', GF + 'Poppins-Bold.ttf'))
pdfmetrics.registerFont(TTFont('PopM', GF + 'Poppins-Medium.ttf'))
from reportlab.lib.fonts import addMapping
addMapping('Pop', 0, 0, 'Pop'); addMapping('Pop', 1, 0, 'PopB')

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fonts import F8

RED = HexColor('#c8102e'); GOLD = HexColor('#f2b705'); MINT = HexColor('#cce8c4'); INK = HexColor('#1b1b24')
NAVY = HexColor('#111133'); WOOD = HexColor('#6b3a1e'); CREAM = HexColor('#fbf6e8')
GROUP = [HexColor(c) for c in ('#884422', '#88ddff', '#ff66bb', '#ff8800', '#ee2222', '#ffee22', '#22aa33', '#2222aa')]

def pix(c, text, x, y, px, col, shadow=None):
    """the game's own 8x8 font, as vector squares"""
    for k, ch in enumerate(text.upper()):
        g = F8.get(ch, F8['?'])
        for gy, row in enumerate(g):
            for gx, b in enumerate(row):
                if b == '#':
                    X = x + (k * 8 + gx) * px; Y = y - gy * px
                    if shadow is not None:
                        c.setFillColor(shadow); c.rect(X + px * 0.6, Y - px * 0.6, px, px, stroke=0, fill=1)
                    c.setFillColor(col); c.rect(X, Y, px * 1.02, px * 1.02, stroke=0, fill=1)
def pixw(text, px): return len(text) * 8 * px

def para(c, html, x, y, w, h, size=8.2, lead=None, col=INK, font='Pop'):
    st = ParagraphStyle('p', fontName=font, fontSize=size, leading=lead or size * 1.35, textColor=col)
    f = Frame(x, y, w, h, leftPadding=0, rightPadding=0, topPadding=0, bottomPadding=0, showBoundary=0)
    parts = [Paragraph(p, st) for p in html.split('\n\n')]
    f.addFromList(parts, c)
    return parts

# ------------------------------------------------------------------ data from the source
src = open(os.path.join(ROOT, 'src', 'board.c')).read()
SQ = re.findall(r'\{(SQ_\w+), (G_\w+|\d+), (\d+), (?:R0|\{[^}]*\}), \d+, "([^"]*)", "([^"]*)"', src)
gsrc = open(os.path.join(ROOT, 'src', 'game.c')).read()
def cards(name):
    blk = gsrc[gsrc.index(name):]
    blk = blk[:blk.index('};')]
    return re.findall(r'"([^"]+)" \}', blk)
CHANCE = cards('chance_cards[16]'); CHEST = cards('chest_cards[16]')

# ================================================================== manual (A5)
W, H = A5; M = 14 * mm
c = canvas.Canvas(os.path.join(OUT, 'StronkieOpoly_Manual.pdf'), pagesize=A5)
c.setTitle('STRONKIE-OPOLY - Instruction Manual'); c.setAuthor('Mark Stronks, Stronkie Soft')
PG = [0]
def page(title):
    PG[0] += 1
    c.setFillColor(CREAM); c.rect(0, 0, W, H, stroke=0, fill=1)
    c.setFillColor(RED); c.rect(0, H - 18 * mm, W, 18 * mm, stroke=0, fill=1)
    c.setFillColor(GOLD); c.rect(0, H - 19 * mm, W, 1 * mm, stroke=0, fill=1)
    px = min(2.4, (W - 2 * M) / (len(title) * 8))
    pix(c, title, M, H - 8 * mm, px, white, HexColor('#000000'))
    # coloured band like the board
    for i in range(8):
        c.setFillColor(GROUP[i]); c.rect(i * W / 8, 8 * mm, W / 8, 2 * mm, stroke=0, fill=1)
    c.setFillColor(INK); c.setFont('Pop', 6.5)
    c.drawString(M, 4 * mm, 'STRONKIE-OPOLY  -  Created By Mark Stronks, Stronkie Soft (c) 2026')
    c.drawRightString(W - M, 4 * mm, str(PG[0]))
def shot(name, x, y, w):
    h = w * 0.8
    c.setFillColor(black); c.rect(x - 1.5, y - 1.5, w + 3, h + 3, stroke=0, fill=1)
    c.drawImage(ImageReader(os.path.join(SH, name)), x, y, w, h)
    return h

# 1 cover
PG[0] += 1
c.setFillColor(NAVY); c.rect(0, 0, W, H, stroke=0, fill=1)
bw = W; bh = bw * 451 / 1600
c.drawImage(ImageReader(BANNER), 0, H - bh - 18 * mm, bw, bh)
pix(c, 'STRONKIE-OPOLY', (W - pixw('STRONKIE-OPOLY', 2.7)) / 2, H - 9 * mm, 2.7, GOLD, RED)
c.setFillColor(white); c.setFont('PopM', 11)
c.drawCentredString(W / 2, H - bh - 30 * mm, 'The property trading game of the Stronkie Universe')
shot('03_cpu_game.png', W / 2 - 45 * mm, 52 * mm, 90 * mm)
c.drawImage(ImageReader(LOGO), W / 2 - 30 * mm, 14 * mm, 60 * mm, 60 * mm * 44 / 158, mask='auto')
c.setFillColor(GOLD); c.setFont('PopB', 9); c.drawCentredString(W / 2, 8 * mm, 'AMIGA 500  -  INSTRUCTION MANUAL  -  V' + VER)
c.showPage()

# 2 welcome + getting started
page('WELCOME')
para(c, """<b>Welcome to STRONKIE-OPOLY</b>, the classic property trading board game where every street,
station and card comes from a Stronkie Soft game. Roll the dice, buy streets from Baseball Dugout to
Champion's Row, build houses and hotels, collect rent and trade with your rivals. The last player who is
not bankrupt wins!

<b>What you need</b><br/>Amiga 500 (68000) with Kickstart 3.1 / Workbench 3.1 and 1 MB chip RAM
(512K + 512K trapdoor). Also runs on Kickstart 1.3, with an ACA500 and in WinUAE. A joystick in port 2
and/or a mouse in port 1.

<b>Loading</b><br/>Floppy: switch on the Amiga with the disk in DF0:. The Stronkie Soft intro plays,
then the title screen. Hard disk or CF card: double-click <i>Install</i> on the disk, or unpack the
hard drive zip. WHDLoad: unpack the WHDLoad zip (WHDLoad must be installed).

<b>Starting a game</b><br/>Press fire on the title screen. Choose START GAME, then set up the four seats:
each can be HUMAN, CPU EASY, CPU NORMAL or NONE (at least two seats must play). Pick a token for every
player: Fluffy Stronkie, Baseball, RC Car, Ghost, Spaceship, Pinball, Battleship, Snake, Robot or Dice.
Choose START THE GAME! Up to four people can play on one Amiga, taking turns.""", M, 22 * mm, W - 2 * M, H - 48 * mm)
c.showPage()

# 3 controls
page('CONTROLS')
para(c, """Everything happens with the buttons in the window at the top of the screen.

<b>Joystick</b>: left, right, up, down move between the buttons, FIRE presses the yellow one.<br/>
<b>Mouse</b>: point at a button and click. Click a street tile to see its card.<br/>
<b>B</b> or the <b>BOARD</b> button: look at the whole tilted board; any key or fire to go back.<br/>
<b>Keyboard</b>: cursor keys + RETURN or SPACE; the keys 1 to 9 press button 1 to 9.

<b>P</b> pause &nbsp;&nbsp; <b>ESC</b> menu (resume, save, music, sound, quit to title)<br/>
<b>M</b> music on/off &nbsp;&nbsp; <b>S</b> sound effects on/off

<b>The screen</b>: the camera follows the tokens along big street tiles (name, picture, price, owner
band, houses). The yellow ticker line tells you what happens, with the round or the timer on the right.
At the bottom every player has a panel: face, coins, jail and Get Out Free cards, and 28 little squares
that light up for each street, station and utility they own. The player whose turn it is has a gold
frame. Manage buttons: BUILD, SELL, MORT (mortgage), REPAY (pay off a mortgage).""", M, 100 * mm, W - 2 * M, H - 126 * mm)
shot('02_buy_street.png', M + 8 * mm, 22 * mm, W - 2 * M - 16 * mm)
c.showPage()

# 4-5 rules
page('THE RULES')
para(c, """<b>Your turn</b>: ROLL the two dice and move. Doubles: roll again - but three doubles in a row send
you to Ghost Trap Jail. Before and after rolling you can MANAGE your properties and TRADE.

<b>START</b> (Stronkie Soft HQ): every time you pass or land on it you collect 200 Stronkie Coins.
Everyone begins with 1500 coins.

<b>Streets, stations, utilities</b>: land on a free one and BUY it for the price on its card, or put it
up for AUCTION: every player may bid (+10, +50, +100 or PASS) and the highest bid wins.
Land on a property of another player and pay the rent.

<b>Colour sets</b>: own all streets of a colour and the rent on the empty streets doubles - and you may
build. Build evenly: a street can't have more than one house more than another street of the same colour.
After 4 houses comes a hotel. Houses are red, hotels green. Sell houses back for half the price.

<b>Stations</b>: rent 25, 50, 100 or 200 for 1-4 stations owned. <b>Utilities</b>: 4 times the dice with
one, 10 times the dice with both.

<b>Mortgage</b>: get half the price of a property from the bank. No rent while it is mortgaged; pay it
off with the mortgage + 10%. Sell the houses of a colour before you mortgage one of its streets.""", M, 22 * mm, W - 2 * M, H - 48 * mm, size=7.8)
c.showPage()
page('MORE RULES')
para(c, """<b>Taxes</b>: Dev Tycoon Tax 200, Slot Machine Jackpot Tax 100.

<b>Chance and Stronkie Chest</b>: draw a card and do what it says. Keep a Get Out of Ghost Trap Jail Free
card until you need it.

<b>Ghost Trap Jail</b>: you go there from "Busted by the Ghost Zappers", a card, or three doubles. In jail
you can pay 50, use a Get Out Free card, or try to roll doubles. After the third failed try you must pay
50. Landing on the jail square by a normal roll means you are just visiting.

<b>Spook City Free Parking</b>: a free rest.

<b>Owing money</b>: if you can't pay, sell houses and mortgage on the Manage screen until you can.
If even that is not enough you are bankrupt: everything goes to the player you owed (or back to the bank).

<b>Trading</b>: choose TRADE, pick a player, then pick properties from both sides (no houses on that
colour) and add coins (+50 / -50 = what you pay or get). OFFER it: a human partner accepts or declines,
a CPU player thinks it over. CPU players also make offers of their own.

<b>Winning</b>: the last player who is not bankrupt wins. With the 30 minute timer the richest player
(coins + properties + houses) wins when the time is up.

<b>Fast Mode</b> (title menu): 1.5x starting money (2250), no auctions. Combine it with the 30 MIN TIMER
for a quick game.""", M, 22 * mm, W - 2 * M, H - 48 * mm, size=7.8)
c.showPage()

# 6 board list
page('THE BOARD')
y = H - 26 * mm
c.setFont('Pop', 6.4)
for i, (typ, grp, price, name, game) in enumerate(SQ):
    col = i // 20; row = i % 20
    x = M + col * (W - 2 * M) / 2
    yy = y - row * 7.6 * mm
    if typ == 'SQ_PROP':
        c.setFillColor(GROUP[int(grp)]); c.rect(x, yy - 1.2 * mm, 3 * mm, 3.6 * mm, stroke=1, fill=1)
    c.setFillColor(INK); c.setFont('PopB', 6.4); c.drawString(x + 4.5 * mm, yy + 0.6 * mm, '%d %s' % (i, name))
    c.setFont('Pop', 5.6)
    extra = ('  %s' % price) if price != '0' else ''
    c.drawString(x + 4.5 * mm, yy - 1.8 * mm, (game if game else {'SQ_CHEST': 'Draw a Stronkie Chest card', 'SQ_CHANCE': 'Draw a Chance card'}.get(typ, '')) + extra)
c.showPage()

# 7 cards
page('THE CARDS')
para(c, '<b>CHANCE</b><br/>' + '<br/>'.join('- ' + t for t in CHANCE), M, 22 * mm, (W - 2 * M) / 2 - 3 * mm, H - 48 * mm, size=6.3)
para(c, '<b>STRONKIE CHEST</b><br/>' + '<br/>'.join('- ' + t for t in CHEST), M + (W - 2 * M) / 2 + 3 * mm, 22 * mm, (W - 2 * M) / 2 - 3 * mm, H - 48 * mm, size=6.3)
c.showPage()

# 8 cpu, save, credits
page('PLAYERS & SAVING')
para(c, """<b>CPU EASY</b> buys almost everything, keeps little cash, builds now and then and is easy to talk
into a deal. <b>CPU NORMAL</b> keeps a cash reserve that grows when the board gets dangerous, goes for
complete colour sets (and blocks yours), builds evenly on the best sets, pays out of jail early but stays in
late, offers trades to finish a set and only accepts good deals.

<b>Saving</b>: at the start of your turn use SAVE (or ESC - SAVE GAME). The game is saved as
StronkieOpoly.save next to the program; on a floppy the disk must not be write protected.
LOAD GAME on the title screen carries on where you left off.

<b>Free demo</b>: two seats, 15 rounds, no saving, no Fast Mode or timer.

<b>Testers wanted!</b> Found a bug or have an idea? Tell me in the comments on the itch.io page or on the
Stronkie Soft Discord.

<b>Credits</b><br/>Game, graphics and music: Mark Stronks, Stronkie Soft<br/>
Boot intro music: "intro numma" by Animal of Superior Art Creations (1996)<br/>
STRONKIE-OPOLY (c) 2026 Stronkie Soft. All names on the board come from Stronkie Soft games.""", M, 70 * mm, W - 2 * M, H - 96 * mm, size=7.6)
c.drawImage(ImageReader(LOGO), W / 2 - 28 * mm, 30 * mm, 56 * mm, 56 * mm * 44 / 158, mask='auto')
c.save()

# ================================================================== box (A3 landscape net)
PW, PH = landscape(A3)
b = canvas.Canvas(os.path.join(OUT, 'StronkieOpoly_Box.pdf'), pagesize=(PW, PH))
b.setTitle('STRONKIE-OPOLY - Box')
FW, FH, D = 140 * mm, 190 * mm, 35 * mm         # front width/height, depth
x0 = (PW - (2 * FW + 2 * D)) / 2; y0 = (PH - FH) / 2
def panel(x, y, w, h, col):
    b.setFillColor(col); b.rect(x, y, w, h, stroke=0, fill=1)
    b.setStrokeColor(HexColor('#999999')); b.setDash(2, 2); b.rect(x, y, w, h, stroke=1, fill=0); b.setDash()
# order: side | front | side | back, top+bottom on the front, glue flap
sx = x0; fx = x0 + D; s2 = fx + FW; bx = s2 + D
for x, w in ((sx, D), (fx, FW), (s2, D), (bx, FW)):
    panel(x, y0, w, FH, NAVY)
panel(fx, y0 + FH, FW, D, RED); panel(fx, y0 - D, FW, D, RED)
b.setFillColor(HexColor('#dddddd')); b.rect(bx + FW, y0 + 6 * mm, 10 * mm, FH - 12 * mm, stroke=1, fill=1)
b.setFillColor(INK); b.setFont('Pop', 6); b.saveState(); b.translate(bx + FW + 6 * mm, y0 + FH / 2); b.rotate(90); b.drawCentredString(0, 0, 'GLUE'); b.restoreState()
# front
bh = FW * 451 / 1600
b.drawImage(ImageReader(BANNER), fx, y0 + FH - bh - 30 * mm, FW, bh)
pix(b, 'STRONKIE-OPOLY', fx + (FW - pixw('STRONKIE-OPOLY', 3.3)) / 2, y0 + FH - 12 * mm, 3.3, GOLD, RED)
b.setFillColor(white); b.setFont('PopM', 11); b.drawCentredString(fx + FW / 2, y0 + FH - 24 * mm, 'The property trading game of the Stronkie Universe')
sw = FW - 30 * mm
b.setFillColor(black); b.rect(fx + 15 * mm - 2, y0 + 45 * mm - 2, sw + 4, sw * 0.8 + 4, stroke=0, fill=1)
b.drawImage(ImageReader(os.path.join(SH, '02_buy_street.png')), fx + 15 * mm, y0 + 45 * mm, sw, sw * 0.8)
b.drawImage(ImageReader(LOGO), fx + FW / 2 - 30 * mm, y0 + 14 * mm, 60 * mm, 60 * mm * 44 / 158, mask='auto')
b.setFillColor(GOLD); b.setFont('PopB', 10); b.drawCentredString(fx + FW / 2, y0 + 7 * mm, 'COMMODORE AMIGA 500  -  1-4 PLAYERS')
# back
pix(b, 'STRONKIE-OPOLY', bx + (FW - pixw('STRONKIE-OPOLY', 2.2)) / 2, y0 + FH - 10 * mm, 2.2, GOLD, RED)
sw2 = (FW - 35 * mm) / 2
for i, n in enumerate(('05_auction.png', '04_chance_card.png', '06_manage.png', '07_trade.png')):
    xx = bx + 15 * mm + (i % 2) * (sw2 + 5 * mm); yy = y0 + FH - 17 * mm - (i // 2 + 1) * (sw2 * 0.8 + 4 * mm)
    b.setFillColor(black); b.rect(xx - 1.5, yy - 1.5, sw2 + 3, sw2 * 0.8 + 3, stroke=0, fill=1)
    b.drawImage(ImageReader(os.path.join(SH, n)), xx, yy, sw2, sw2 * 0.8)
para(b, """<font color="#ffd21a"><b>Buy the Stronkie Universe!</b></font> Every street, station and card comes from a
Stronkie Soft game: Ghost Zappers Alley, Snake Garden, Battleship Harbour, Dev Tycoon Tower, Champion's Row...<br/>
- Classic rules: houses, hotels, rent, mortgages, auctions, trading, Ghost Trap Jail, bankruptcy<br/>
- 1-4 players, human or CPU (Easy / Normal), on one Amiga<br/>
- 16 Chance + 16 Stronkie Chest cards from the Stronkie Universe<br/>
- Fast Mode with a 30 minute timer - save your game to floppy<br/>
- Joystick or mouse, chiptune music and sound effects""", bx + 10 * mm, y0 + 28 * mm, FW - 20 * mm, 50 * mm, size=7, col=white)
b.setFillColor(GOLD); b.rect(bx + 10 * mm, y0 + 8 * mm, FW - 20 * mm, 18 * mm, stroke=0, fill=1)
b.setFillColor(INK); b.setFont('PopB', 7.5); b.drawString(bx + 13 * mm, y0 + 20.5 * mm, 'SYSTEM REQUIREMENTS')
b.setFont('Pop', 6.8)
b.drawString(bx + 13 * mm, y0 + 15.5 * mm, 'Amiga 500, 68000, Kickstart 3.1 / Workbench 3.1, 1 MB chip RAM (512K + 512K trapdoor)')
b.drawString(bx + 13 * mm, y0 + 11 * mm, 'Joystick (port 2) and/or mouse - floppy, hard disk installer, WHDLoad')
# sides
for x in (sx, s2):
    b.saveState(); b.translate(x + D / 2, y0 + FH / 2); b.rotate(90)
    pix(b, 'STRONKIE-OPOLY', -pixw('STRONKIE-OPOLY', 1.9) / 2, 6, 1.9, GOLD, RED)
    b.setFillColor(white); b.setFont('Pop', 7); b.drawCentredString(0, -8 * mm, 'STRONKIE SOFT  -  AMIGA 500  -  V' + VER)
    b.restoreState()
for yy in (y0 + FH, y0 - D):
    pix(b, 'STRONKIE-OPOLY', fx + (FW - pixw('STRONKIE-OPOLY', 1.9)) / 2, yy + D / 2 + 6, 1.9, white, INK)
b.setFillColor(INK); b.setFont('Pop', 7); b.drawString(10 * mm, 8 * mm, 'Print on A3 (no scaling), cut along the outline, fold on the dashed lines, glue the flap.')
b.save()

# ================================================================== disk labels (A4)
A4W, A4H = A4
d = canvas.Canvas(os.path.join(OUT, 'StronkieOpoly_DiskLabels.pdf'), pagesize=A4)
d.setTitle('STRONKIE-OPOLY - Disk labels')
LW, LH = 70 * mm, 75 * mm
for k in range(6):
    x = 25 * mm + (k % 2) * (LW + 10 * mm); y = A4H - 30 * mm - (k // 2 + 1) * (LH + 8 * mm)
    demo = k >= 4
    d.setFillColor(NAVY); d.rect(x, y, LW, LH, stroke=0, fill=1)
    d.setStrokeColor(HexColor('#999999')); d.setDash(2, 2); d.rect(x, y, LW, LH, stroke=1, fill=0); d.setDash()
    bh = LW * 451 / 1600
    d.drawImage(ImageReader(BANNER), x, y + LH - bh - 13 * mm, LW, bh)
    pix(d, 'STRONKIE-OPOLY', x + (LW - pixw('STRONKIE-OPOLY', 1.6)) / 2, y + LH - 5 * mm, 1.6, GOLD, RED)
    d.setFillColor(white); d.setFont('PopB', 8)
    d.drawCentredString(x + LW / 2, y + LH - bh - 19 * mm, 'FREE DEMO' if demo else 'FULL GAME  V' + VER)
    d.setFont('Pop', 6)
    d.drawCentredString(x + LW / 2, y + LH - bh - 24 * mm, 'Amiga 500 - KS 3.1 - 1 MB chip RAM')
    d.drawImage(ImageReader(LOGO), x + LW / 2 - 18 * mm, y + 9 * mm, 36 * mm, 36 * mm * 44 / 158, mask='auto')
    d.setFillColor(GOLD); d.setFont('Pop', 5.6)
    d.drawCentredString(x + LW / 2, y + 4 * mm, 'Created By Mark Stronks, Stronkie Soft (c) 2026')
d.setFillColor(INK); d.setFont('Pop', 7); d.drawString(25 * mm, 15 * mm, 'Print on A4 (no scaling) or on label paper, cut along the dashed lines. 4 full game + 2 demo labels.')
d.save()
print('print kit done:', ', '.join(sorted(os.listdir(OUT))))
