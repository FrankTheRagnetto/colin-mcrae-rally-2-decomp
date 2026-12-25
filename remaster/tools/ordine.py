#!/usr/bin/env python3
"""ordine.py — which piece of the Panda is drawn over which: worked out once, kept in tools/ordine.json, used by auto.py.

    python3 remaster/tools/ordine.py <disc.cue>        (about five minutes, after a build; only when the model changes)

The console has no true depth. The game sorts a car's triangles by their middle distance in steps of 29 CENTIMETRES (3.5 a
metre: read on the running game, every triangle within one step), plus a fixed number a piece; in the same step the one written first in the file is drawn last, on top. On the tail of the Panda
the bar over the plate and the edge of the bumper fell in one step or the next as the car moved: they came and went.
Here the same sum the game does (SLUS/80019090, GAME/8005F438) is made from many places of the camera and
compared, dot by dot, with what is really in front; then the triangles are put in the best order, and the small ones of
the shell that must win pass to piece 8, "what sits on the shell", which is drawn two steps nearer.
"""
import json, math, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import auto, bfl
PLAN = os.path.join(HERE, "ordine.json")
WRITTEN = [14, 8, 7, 6, 5, 4, 3, 2, 1]       # the order in which the game goes through the pieces of auto.py
CLOSER = {8: .045, 14: .06, 7: -.2}          # what lies on something wins over it (the corners stand on a 3 cm grid)
STEP = 3.5                                   # depth steps a metre
W, H, FOCAL = 200, 150, 224.0


def nudges(yaw):
    """what the game adds to each piece, by the side the camera sees (GAME/8005F438); yaw 0 = from behind"""
    n = {1: 1, 2: 1, 3: 1, 4: 1, 5: 1, 6: 2, 7: 0, 8: -1, 14: -2}
    c, s = math.cos(yaw), math.sin(yaw)
    if c > abs(s):
        n[3] -= 1; n[4] -= 1
    elif -c > abs(s):
        n[6] += 1; n[8] += 1; n[7] += 1
    return n


def places():
    r = np.random.default_rng(151)
    out = [(r.normal(0, .3), r.uniform(.10, .32), r.uniform(4.8, 7.5), 1.0) for _ in range(110)]        # the race: from behind
    return out + [(r.uniform(-math.pi, math.pi), r.uniform(.03, .4), r.uniform(4.5, 9), .35) for _ in range(90)]


class Scene:
    """all the dots every triangle covers, from every place, and who is really in front there"""
    def __init__(self, tris):                # [(piece, corners 3x3 in metres, middle colour, holes)]
        self.piece = np.array([t[0] for t in tris])
        V = np.array([t[1] for t in tris])
        self.colour = np.array([t[2] for t in tris])
        self.views = []
        near = np.array([CLOSER.get(p, 0) for p in self.piece])
        for yaw, pitch, dist, weight in places():
            d = np.array([-math.cos(yaw) * math.cos(pitch), math.sin(pitch), math.sin(yaw) * math.cos(pitch)])
            right = np.cross([0, 1, 0], -d)
            right /= np.linalg.norm(right)
            q = (V - np.array([0, .1, 0]) - d * dist) @ np.stack([right, np.cross(-d, right), -d]).T
            z = q[..., 2]
            xy = np.stack([W / 2 + FOCAL * q[..., 0] / z, H / 2 - FOCAL * q[..., 1] / z], -1)
            a, b = xy[:, 1] - xy[:, 0], xy[:, 2] - xy[:, 0]
            area = a[:, 0] * b[:, 1] - a[:, 1] * b[:, 0]
            step = (np.floor(z * STEP * 64).sum(1) * 1365 / 4096).astype(int) >> 6
            dots, who, deep = [], [], []
            for i in np.nonzero((area > 0) & (self.piece != 7))[0]:
                p = xy[i]
                x0, y0 = np.maximum(p.min(0).astype(int), 0)
                x1, y1 = np.minimum(p.max(0).astype(int) + 2, (W, H))
                if x0 >= x1 or y0 >= y1:
                    continue
                X, Y = np.meshgrid(np.arange(x0, x1), np.arange(y0, y1))
                w1 = ((X + .5 - p[0, 0]) * b[i, 1] - (Y + .5 - p[0, 1]) * b[i, 0]) / area[i]
                w2 = (a[i, 0] * (Y + .5 - p[0, 1]) - a[i, 1] * (X + .5 - p[0, 0])) / area[i]
                m = (w1 >= 0) & (w2 >= 0) & (w1 + w2 <= 1)
                if tris[i][3]:
                    (o, s, t), nothing = tris[i][3]
                    u, v = [np.clip(o[j] + w1 * (s[j] - o[j]) + w2 * (t[j] - o[j]), 0, 255).astype(int) for j in (0, 1)]
                    m &= ~nothing[v, u]
                if m.any():
                    zz = 1 / ((1 - w1 - w2)[m] / z[i, 0] + w1[m] / z[i, 1] + w2[m] / z[i, 2]) - near[i]
                    dots.append(Y[m] * W + X[m]); who.append(np.full(m.sum(), i)); deep.append(zz)
            dots, who, deep = map(np.concatenate, (dots, who, deep))
            o = np.lexsort((deep, dots))
            dots, who = dots[o], who[o]
            first = np.r_[True, dots[1:] != dots[:-1]]
            true = who[first][np.cumsum(first) - 1]
            many = ~(first & np.r_[first[1:], True])         # dots with one triangle only are always right
            self.views.append((dots[many], who[many], true[many], step, nudges(yaw), weight, first.sum()))

    def wrong(self, piece, base, rank, pairs=None):
        """share of the car's dots with the wrong colour, by place; piece, rank: arrays by triangle; base: number a piece"""
        total = 0
        for dots, who, true, step, nudge, weight, size in self.views:
            level = step + np.array([base.get(p, 0) + nudge.get(p, 0) for p in range(15)])[piece]
            key = level[who].astype(np.int64) * 1000000 + rank[who]
            o = np.lexsort((key, dots))
            first = np.r_[True, dots[o][1:] != dots[o][:-1]]
            got, want = who[o][first], true[o][first]
            bad = (got != want) & (np.abs(self.colour[got] - self.colour[want]).sum(1) > 24)
            total += weight * bad.sum() / size
            if pairs is not None:
                for g, w in zip(got[bad], want[bad]):
                    pairs[(w, g)] = pairs.get((w, g), 0) + weight
        return 100 * total / sum(v[5] for v in self.views)


def ranks(piece, order):
    """order = triangles, first written first -> the number that decides in the same step"""
    at = np.array([WRITTEN.index(p) for p in piece]) * 10000
    at[order] += np.arange(len(order))
    return at


def best(cue, level):
    plain = auto.build(cue, level, plan={}, write=False)
    f, sources = bfl.blocks(plain[0]), plain[1]
    tris = auto.triangles(f[1], f[5])
    ids = [(p, k) for p, rows in tris.items() for k in range(len(rows))]
    flat = [(p, *tris[p][k]) for p, k in ids]
    scene = Scene(flat)
    piece = scene.piece.copy()
    base = {p: 1 for p in WRITTEN}
    base[7] = auto.BEHIND
    order = np.arange(len(flat))
    now = start = scene.wrong(piece, base, ranks(piece, order))
    print(level, "%d triangles, wrong dots %.2f%%" % (len(flat), now), flush=True)
    wins = {}                                # who must be over whom, wherever both cover a dot
    for dots, who, true, _, _, weight, _ in scene.views:
        k = (true.astype(np.int64) * 4096 + who)[true != who]
        for v, n in zip(*np.unique(k, return_counts=True)):
            wins[int(v)] = wins.get(int(v), 0) + n * weight
    w = np.zeros((len(flat), len(flat)))
    for v, n in wins.items():
        w[v >> 12, v & 4095] = n
    order = list(np.argsort(-(w.sum(1) - w.sum(0)) / (w.sum(1) + w.sum(0) + 1)))
    for _ in range(40):                      # each one goes up or down to where it disagrees the least
        moved = False
        for t in list(order):
            i = order.index(t)
            rest = order[:i] + order[i + 1:]
            cost = np.r_[0, np.cumsum(w[t, rest] - w[rest, t])]       # written after k others: those are over it
            k = int(np.argmin(cost))
            if cost[k] < cost[i] - 1e-9:
                order = rest[:k] + [t] + rest[k:]
                moved = True
        if not moved:
            break
    order = np.array(order)
    if not auto.LEVELS[level]["inside"]:    # windows one cannot see through: they may stand anywhere, not only far back
        base[6] = min(range(-5, 4), key=lambda n: scene.wrong(piece, {**base, 6: n}, ranks(piece, order)))
    trial = scene.wrong(piece, base, ranks(piece, order))
    print("  in the best order %.2f%%" % trial, flush=True)
    now = trial
    moved = []
    for turn in range(120):
        pairs = {}
        scene.wrong(piece, base, ranks(piece, order), pairs)
        lost = {}
        for (a, b), n in pairs.items():
            if piece[a] == 5:
                lost[a] = lost.get(a, 0) + n
        tried = False
        for a in sorted(lost, key=lambda t: -lost[t])[:20]:
            piece[a] = 8
            trial = scene.wrong(piece, base, ranks(piece, order))
            if trial < now - .003 and len(moved) < 90:
                now, tried = trial, True
                moved.append(a)
                break
            piece[a] = 5
        if not tried:
            break
    for t in list(moved):                    # any that is no longer needed goes back
        piece[t] = 5
        trial = scene.wrong(piece, base, ranks(piece, order))
        if trial <= now + .001:
            now = trial
            moved.remove(t)
        else:
            piece[t] = 8
    src = [sources[p][k] for p, k in ids]
    while True:                              # the disc has a fixed room for the file: the last found gain the least
        plan = {"over": sorted(int(src[t]) for t in moved), "order": [int(src[t]) for t in order if piece[t] in (5, 6, 8, 14)], "windows": base[6]}
        try:
            auto.build(cue, level, plan=plan, write=False)
            break
        except SystemExit:
            if not moved:
                raise
            piece[moved.pop()] = 5
    now = scene.wrong(piece, base, ranks(piece, order))
    print("  with %d small ones moved to piece 8: %.2f%%" % (len(moved), now), flush=True)
    return {"wrong before": round(start, 2), "wrong after": round(now, 2), **plan}


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    plan = {level: best(sys.argv[1], level) for level in auto.LEVELS if not auto.LEVELS[level]["one"]}
    json.dump(plan, open(PLAN, "w"))
