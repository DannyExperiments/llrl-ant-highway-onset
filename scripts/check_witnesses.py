"""Check exact onsets by comparing the board one period apart on the future sweep."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORD = (ROOT / "claim/word.txt").read_text().strip()
PERIOD = 384
MOVES = [(0, -1), (1, 0), (0, 1), (-1, 0)]


def run(cells, steps):
    board = {(x, y): c for x, y, c in cells}
    x = y = heading = 0
    history = []
    for _ in range(steps):
        pos = (x, y)
        color = board.get(pos, 0)
        history.append((x, y, color))
        if color == 3:
            del board[pos]
        else:
            board[pos] = color + 1
        heading = (heading + (1 if color == 2 else -1)) % 4
        dx, dy = MOVES[heading]
        x, y = x + dx, y + dy
    return board, (x, y, heading), history


def certificate(cells, onset, phase):
    before, (x, y, heading), prefix = run(cells, onset)
    after, (u, v, final_heading), trace = run(cells, onset + PERIOD)
    dx, dy = u - x, v - y
    expected = WORD[phase:] + WORD[:phase]
    period = trace[onset:]
    assert "".join(str(color) for _, _, color in period) == expected
    assert final_heading == heading and abs(dx) == abs(dy) == 4
    assert onset == 0 or prefix[-1][2] != int(expected[-1])
    translated = {(a - dx, b - dy): color for (a, b), color in after.items()}
    for a, b in before.keys() | translated.keys():
        if before.get((a, b), 0) == translated.get((a, b), 0):
            continue
        for c, d, _ in period:
            n, remainder = divmod(a - c, dx)
            if remainder == 0 and n >= 0 and b == d + n * dy:
                return False, (x, y, dx, dy)
    return True, (x, y, dx, dy)


def main():
    assert len(WORD) == PERIOD and set(WORD) == set("0123")
    assert len({WORD[i:] + WORD[:i] for i in range(PERIOD)}) == PERIOD
    assert certificate([], 256241, 0)[0]
    sets = [json.loads((ROOT / "claim" / name).read_text())
            for name in ("seeds.json", "nine-candidate.json")]
    for budget, onset, seed in sorted(sets[0] + sets[1]):
        assert budget == len(seed) == len({(x, y) for x, y, _ in seed})
        assert all(0 < color < 4 for _, _, color in seed)
        passed, (x, y, dx, dy) = certificate(seed, onset, 263)
        assert passed
        poison = seed + [[x + 10000 * dx, y + 10000 * dy, 1]]
        assert not certificate(poison, onset, 263)[0]
        print(f"{budget} cells: first onset {onset}; phase 263; far-sweep negative passed")


if __name__ == "__main__":
    main()
