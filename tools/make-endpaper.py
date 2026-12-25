#!/usr/bin/env python3
"""Marbled endpaper: thin bands of black, oxblood and red ink dragged by a comb, first one way, then the other. Tileable."""
from pathlib import Path
import numpy as np
from PIL import Image
T = Path(__file__).resolve().parent.parent / "assets/tex"
rng = np.random.default_rng(21)
N, SS = 1536, 2
M = N * SS
def noise(cut):
    f = np.hypot(np.fft.fftfreq(M)[:, None] * M, np.fft.rfftfreq(M)[None] * M)
    s = (rng.normal(size=f.shape) + 1j * rng.normal(size=f.shape)) * np.exp(-(f / cut) ** 2); s[0, 0] = 0
    n = np.fft.irfft2(s, (M, M)); return n / n.std()
y, x = np.mgrid[0:M, 0:M] / M
def comb(t, teeth):                      # how far ink is dragged: cusps at the teeth, slack between
    d = np.abs((t * teeth) % 1 - 0.5) * 2
    return np.exp(-3.2 * (1 - d))
u = x + 0.012 * noise(5)
v = y + 0.012 * noise(5)
v = v + 0.075 * comb(u, 8) - 0.075 * comb(u + 1 / 16, 8)
u = u + 0.012 * comb(v, 5)
v = v + 0.006 * noise(14)
inks = np.array([[.030, .010, .012], [.30, .014, .018], [.030, .010, .012], [.62, .040, .036], [.10, .010, .014], [.42, .020, .024], [.022, .008, .010], [.78, .16, .11]])
w = np.array([1.5, 1.0, 1.1, .45, 1.0, .8, 1.4, .13])
def bands(t):
    e = np.concatenate([[0], np.cumsum(w) / w.sum()])
    return np.clip(np.searchsorted(e, t % 1, side="right") - 1, 0, len(w) - 1)
img = inks[bands(v * 13 + 0.35 * noise(4))]
img = img * (1 + 0.10 * noise(40) + 0.05 * rng.normal(size=(M, M)))[..., None]
img = np.clip(img, 0, 1).reshape(N, SS, N, SS, 3).mean((1, 3))
Image.fromarray((img * 255).astype(np.uint8)).save(T / "endpaper.jpg", quality=92)
