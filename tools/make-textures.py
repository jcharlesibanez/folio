#!/usr/bin/env python3
"""Builds the generated textures in assets/tex from the CC0 photos plus some noise."""
from pathlib import Path
import numpy as np
from PIL import Image

import sys
T = Path(__file__).resolve().parent.parent / "assets/tex"
rng = np.random.default_rng(4)

def noise(h, w, beta, stretch=(1, 1)):
    """Tileable 1/f^beta noise, mean 0, std 1."""
    fy = np.fft.fftfreq(h)[:, None] * h * stretch[0]
    fx = np.fft.rfftfreq(w)[None] * w * stretch[1]
    f = np.hypot(fy, fx); f[0, 0] = 1
    s = (rng.normal(size=f.shape) + 1j * rng.normal(size=f.shape)) / f ** (beta / 2)
    s[0, 0] = 0
    n = np.fft.irfft2(s, (h, w))
    return n / n.std()

def save(name, a):
    Image.fromarray(np.clip(a * 255 + 0.5, 0, 255).astype(np.uint8)).save(T / name)

def normal(h, strength):
    dx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * strength
    dy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * strength
    n = np.dstack([-dx, dy, np.ones_like(h)])
    return n / np.linalg.norm(n, axis=2, keepdims=True) * 0.5 + 0.5

# Neutral cloth and leather, so the scene can dye them any colour
for src, out, level in (("rough_linen_diff.jpg", "linen_grey.jpg", 0.80), ("leather_red_03_diff.jpg", "leather_grey.jpg", 0.62)):
    g = np.asarray(Image.open(T / src).convert("RGB").resize((2048, 2048), Image.LANCZOS)).astype(float) / 255
    g = g.mean(2)
    g = np.clip(level + (g - g.mean()) * (0.16 / g.std()) * 0.7, 0, 1)
    Image.fromarray((np.dstack([g] * 3) * 255).astype(np.uint8)).save(T / out, quality=93)

# Desk wood: the photo, lifted so the grain still reads in a dark room
d0 = np.asarray(Image.open(T / "dark_wood_diff.jpg").convert("RGB")).astype(np.float32) / 255
d0 = np.clip((0.82 * d0 + 0.18 * d0.mean(2, keepdims=True)) ** 0.80 * np.array([1.16, 1.0, 0.92], np.float32), 0, 1)
Image.fromarray((d0 * 255).astype(np.uint8)).save(T / "desk.jpg", quality=93)

# Fore-edge of a page block: thin sheets, seen side on. v = up through the stack.
h, w = 1024, 1024
sheet = np.repeat(rng.normal(size=h // 4), 4)[:, None]
line = np.tile(np.array([0.55, 0.95, 1.0, 0.95]), h // 4)[:, None]
wave = noise(h, w, 2.4, (0.15, 5))
a = 0.83 * (0.72 + 0.28 * line) * (1 + 0.055 * sheet) * (1 + 0.035 * wave)
save("edges_diff.png", np.dstack([a * 1.03, a * 0.985, a * 0.885]))
save("edges_nor.png", normal((line + 0.35 * sheet + 0.2 * wave) * np.ones((1, w)), 0.8))

# Paper: fine tooth plus a very slight cockle
save("paper_nor.png", normal(noise(1024, 1024, 0.9) + 0.0, 0.055))

# Smudges and soft wear for lacquer, glaze and glass roughness
s = noise(1024, 1024, 2.6)
save("smudge.png", np.dstack([np.clip(0.55 + 0.16 * s, 0, 1)] * 3))

# Room reflections: dark red room, the rose window straight ahead (-Z), a lamp up to the left.
H, W = 512, 1024
th = (np.arange(H) + 0.5) / H * np.pi
ph = (np.arange(W) + 0.5) / W * 2 * np.pi
d = np.stack(np.broadcast_arrays(np.sin(th)[:, None] * np.sin(ph - np.pi), np.cos(th)[:, None], -np.sin(th)[:, None] * -np.cos(ph)), 2)
# x = right, y = up, z = towards the viewer; centre of the picture looks along -Z
d[..., 2] = -np.sin(th)[:, None] * np.cos(ph - np.pi)
def sm(a, b, x):
    x = np.clip((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x)
room = np.array([0.020, 0.0065, 0.0060]) * (0.6 + 0.7 * sm(-0.2, 0.9, d[..., 1]))[..., None]
front = d[..., 2] < -0.05
with np.errstate(divide="ignore", invalid="ignore"):
    wx, wy = d[..., 0] / -d[..., 2], d[..., 1] / -d[..., 2]
win = front * sm(0.95, 0.8, np.abs(wx)) * sm(0.02, 0.1, wy) * sm(0.95, 0.82, wy)
win *= 1 - 0.85 * (np.abs(wx) < 0.03)
win *= 0.25 + 1.0 * sm(0.62, 0.15, wy)
room += win[..., None] * np.array([0.85, 0.035, 0.03])
lamp = np.array([-0.62, 0.72, -0.35]); lamp /= np.linalg.norm(lamp)
c = d @ lamp
room += (sm(0.975, 0.985, c) * 2.2 + sm(0.75, 1.0, c) * 0.03)[..., None] * np.array([1.0, 0.72, 0.42])
soft = d @ (np.array([0.75, 0.6, 0.45]) / np.linalg.norm([0.75, 0.6, 0.45]))        # dim fill from the right
room += (sm(0.7, 0.98, soft) * 0.05)[..., None] * np.array([1.0, 0.42, 0.34])
door = d[..., 2] > 0.05                           # a half-open door behind you, for highlights on glossy things
with np.errstate(divide="ignore", invalid="ignore"):
    bx, by = d[..., 0] / d[..., 2], d[..., 1] / d[..., 2]
room += (door * sm(0.42, 0.46, bx) * sm(0.98, 0.94, bx) * sm(-0.7, -0.6, by) * sm(1.25, 1.2, by) * 0.75)[..., None] * np.array([1.0, 0.70, 0.52])
room = np.roll(room, -W // 4, 1)              # Qt puts +X, not -Z, in the middle of the picture
m = room.max(2); e = np.where(m > 1e-9, np.floor(np.log2(np.maximum(m, 1e-9))) + 1, 0)
rgbe = np.dstack([np.clip(room / 2.0 ** e[..., None] * 256, 0, 255), e + 128]).astype(np.uint8)
with open(T / "room.hdr", "wb") as f:
    f.write(b"#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y %d +X %d\n" % (H, W))
    for row in rgbe:                       # new-style RLE header, stored as literal runs
        f.write(bytes([2, 2, W >> 8, W & 255]))
        for ch in range(4):
            r = row[:, ch].tobytes()
            for k in range(0, W, 128): f.write(bytes([len(r[k:k + 128])]) + r[k:k + 128])
