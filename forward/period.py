from collections import defaultdict, Counter
from pathlib import Path
vecs = [(0,-1),(1,0),(0,1),(-1,0)]
board = defaultdict(int)
positions = []
word = []
x = y = h = 0
for i in range(260000):
    positions.append((x,y,h))
    c = board[x,y]
    word.append(c)
    board[x,y] = (c + 1) % 4
    h = (h + (1 if c == 2 else -1)) % 4
    dx, dy = vecs[h]
    x += dx
    y += dy
s = 256241
p = 384
print('positions', positions[s], positions[s+p],positions[s+2*p])
print('earlier mismatch', word[s-1], word[s+p-1])
print('matches for observed tail', word[s:-p] == word[s+p:])
print('distinct phases', len({tuple(word[s+i:s+i+p]) for i in range(p)}))
wt = word[s:s+p]
Path('word.txt').write_text(''.join(map(str,wt))+'\n')
