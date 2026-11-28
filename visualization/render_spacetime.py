"""Plot the nine-cell ant trajectory in (east, south, update) space."""
from pathlib import Path
import json
from math import cos, sin, pi
from PIL import Image, ImageDraw, ImageFont

folder = Path(__file__).resolve().parent
_, onset, cells = json.loads((folder.parent / 'claim/nine-candidate.json').read_text())[0]
board = {(x,y): colour for x,y,colour in cells}
steps = [(0,-1),(1,0),(0,1),(-1,0)]
x = y = heading = 0
positions = []
for t in range(onset + 49):
    positions.append((x,y,t))
    c = board.get((x,y),0)
    board[x,y] = (c+1)%4
    heading = (heading + (1 if c == 2 else -1)) % 4
    dx,dy = steps[heading]
    x,y = x+dx,y+dy

frames = []
font = ImageFont.load_default(size=18)
small = ImageFont.load_default(size=15)
for frame in range(48):
    a = 2*pi*frame/48
    def xy(x,y,t):
        return (330 + 21*(x*cos(a)-y*sin(a)),
                335 + 9*(x*sin(a)+y*cos(a)) - 1.65*t)
    im = Image.new('RGB',(680,435),'#faf9f4')
    d = ImageDraw.Draw(im)
    d.text((20,12),'When does the nine-cell seed enter the highway?',font=font,fill='#17383a')
    d.text((20,42),'The floor is the square lattice. Height counts updates.',font=small,fill='#3a5455')
    for i in range(-5,6):
        d.line([xy(i,-5,0),xy(i,5,0)],fill='#ccd6cf')
        d.line([xy(-5,i,0),xy(5,i,0)],fill='#ccd6cf')
    for x,y,c in cells:
        u,v = xy(x,y,0)
        d.ellipse([u-3,v-3,u+3,v+3],fill='#65528a')
    for t in range(1,len(positions)):
        d.line([xy(*positions[t-1]),xy(*positions[t])],fill='#2a7473' if t<=onset else '#ba540d',width=3)
    u,v=xy(*positions[onset])
    d.ellipse([u-5,v-5,u+5,v+5],fill='#7d3000',outline='#ffffff')
    d.text((u+9,v-12),'79',font=small,fill='#682800')
    d.text((20,405),'Purple: initial paint     Teal: transient     Orange: first 48 highway steps',font=small,fill='#17383a')
    frames.append(im)
frames[0].save(folder/'spacetime.gif',save_all=True,append_images=frames[1:],duration=100,loop=0,optimize=True)
