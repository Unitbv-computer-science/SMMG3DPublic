#!/usr/bin/env python3
"""Genereaza texturile procedurale folosite in laboratoarele 10-12.

Toate texturile sunt create din zgomot, deci nu au restrictii de licenta:
  resources/textures/skybox_night/*.jpg   cer de noapte cu stele (cubemap, Lab 10)
  resources/textures/terrain/*.png        iarba, piatra, zapada, nisip (repetabile, Lab 11-12)
  resources/textures/water/*.png          harta DuDv si harta de normale (repetabile, Lab 12)
  resources/textures/bricks*.png, stones.png  caramizi (+ harta de normale) si pietre (Lab 5, 7)

Necesita numpy si Pillow:  pip install numpy pillow
Utilizare:  python tools/generate_textures.py
"""

from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent / "resources" / "textures"
RNG = np.random.default_rng(2027)


def tileable_noise(size: int, beta: float) -> np.ndarray:
    """Zgomot periodic (se repeta fara cusaturi): zgomot alb filtrat in domeniul frecventa, spectru 1/f^beta."""
    white = RNG.standard_normal((size, size))
    fx = np.fft.fftfreq(size)[:, None]
    fy = np.fft.fftfreq(size)[None, :]
    f = np.sqrt(fx * fx + fy * fy)
    f[0, 0] = 1.0
    spectrum = np.fft.fft2(white) / f**beta
    spectrum[0, 0] = 0.0
    noise = np.real(np.fft.ifft2(spectrum))
    noise -= noise.min()
    return noise / noise.max()


def save_rgb(path: Path, rgb: np.ndarray) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    img = Image.fromarray(np.clip(rgb * 255.0, 0, 255).astype(np.uint8), "RGB")
    if path.suffix == ".jpg":
        img.save(path, quality=90)
    else:
        img.save(path, optimize=True)
    print("scris", path.relative_to(ROOT.parent.parent))


def terrain_textures(size: int = 512) -> None:
    n1 = tileable_noise(size, 1.6)
    n2 = tileable_noise(size, 2.2)
    fine = tileable_noise(size, 0.8)

    grass = np.stack([0.18 + 0.12 * n1, 0.38 + 0.2 * n2, 0.10 + 0.06 * fine], axis=-1)
    grass *= (0.85 + 0.3 * fine)[..., None]
    save_rgb(ROOT / "terrain" / "grass.png", grass)

    cracks = np.abs(tileable_noise(size, 1.2) - 0.5) < 0.02
    base = 0.35 + 0.35 * n2 + 0.15 * fine
    rock = np.stack([base, base * 0.97, base * 0.92], axis=-1)
    rock[cracks] *= 0.55
    save_rgb(ROOT / "terrain" / "rock.png", rock)

    snow = 0.86 + 0.1 * n1 + 0.04 * fine
    save_rgb(ROOT / "terrain" / "snow.png", np.stack([snow * 0.97, snow * 0.98, snow], axis=-1))


def water_textures(size: int = 512) -> None:
    height = 0.6 * tileable_noise(size, 2.0) + 0.4 * tileable_noise(size, 1.4)
    # Derivate centrale periodice (np.roll pastreaza repetabilitatea).
    dx = (np.roll(height, -1, axis=1) - np.roll(height, 1, axis=1)) * 0.5
    dy = (np.roll(height, -1, axis=0) - np.roll(height, 1, axis=0)) * 0.5
    strength = 1.0 / max(np.abs(dx).max(), np.abs(dy).max())
    nx, ny = -dx * strength, -dy * strength
    nz = np.full_like(nx, 2.5)
    length = np.sqrt(nx * nx + ny * ny + nz * nz)
    normal = np.stack([nx / length, ny / length, nz / length], axis=-1) * 0.5 + 0.5
    save_rgb(ROOT / "water" / "normal.png", normal)

    # DuDv: deplasarea coordonatelor de textura, codificata in canalele R si G in [0, 1].
    dudv = np.stack([dx * strength * 0.5 + 0.5, dy * strength * 0.5 + 0.5, np.zeros_like(dx)], axis=-1)
    save_rgb(ROOT / "water" / "dudv.png", dudv)


def night_sky(size: int = 512) -> None:
    # Directia fiecarui pixel pentru fiecare fata, dupa conventia OpenGL pentru cubemap.
    c = (np.arange(size) + 0.5) / size * 2.0 - 1.0
    s, t = np.meshgrid(c, c)
    faces = {
        "right": (np.ones_like(s), -t, -s),
        "left": (-np.ones_like(s), -t, s),
        "top": (s, np.ones_like(s), t),
        "bottom": (s, -np.ones_like(s), -t),
        "front": (s, -t, np.ones_like(s)),
        "back": (-s, -t, -np.ones_like(s)),
    }
    for name, (x, y, z) in faces.items():
        y = y / np.sqrt(x * x + y * y + z * z)
        horizon = np.clip(1.0 - np.abs(y), 0.0, 1.0) ** 6
        sky = np.stack([0.01 + 0.05 * horizon, 0.015 + 0.07 * horizon, 0.04 + 0.16 * horizon], axis=-1)
        sky[y < 0] *= 0.35
        stars = RNG.random((size, size))
        bright = RNG.random((size, size))
        mask = (stars > 0.9975) & (y > -0.05)
        sky[mask] = (0.6 + 0.4 * bright[mask])[:, None] * np.array([1.0, 0.97, 0.9])
        save_rgb(ROOT / "skybox_night" / f"{name}.jpg", sky)


def sand_texture(size: int = 512) -> None:
    grains = RNG.random((size, size))
    ripples = tileable_noise(size, 2.4)
    base = 0.62 + 0.18 * ripples + 0.12 * (grains - 0.5)
    save_rgb(ROOT / "terrain" / "sand.png", np.stack([base, base * 0.88, base * 0.66], axis=-1))


def normal_from_height(height: np.ndarray, strength: float) -> np.ndarray:
    dx = (np.roll(height, -1, axis=1) - np.roll(height, 1, axis=1)) * 0.5 * strength
    dy = (np.roll(height, -1, axis=0) - np.roll(height, 1, axis=0)) * 0.5 * strength
    # Harta de normale in spatiul tangent: x = dreapta (u), y = sus (v), z = in afara suprafetei.
    # Imaginea se incarca intoarsa pe verticala (v creste in sus), deci y = +dy al randurilor.
    n = np.stack([-dx, dy, np.ones_like(dx)], axis=-1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    return n * 0.5 + 0.5


def bricks_texture(size: int = 512) -> None:
    rows, cols, mortar = 8, 4, 0.06
    y, x = np.mgrid[0:size, 0:size] / size
    row = np.floor(y * rows)
    xs = x * cols + 0.5 * (row % 2)  # fiecare rand este decalat cu o jumatate de caramida
    fx, fy = xs % 1.0, (y * rows) % 1.0
    edge = np.minimum(np.minimum(fx, 1 - fx) * 2.0 / cols * rows, np.minimum(fy, 1 - fy) * 2.0)
    brick = np.clip((edge - mortar) / 0.05, 0.0, 1.0)  # 0 in mortar, 1 pe caramida, rotunjit la margine
    rough = tileable_noise(size, 1.8)
    tone = RNG.random((rows, cols + 1))[row.astype(int), np.floor(xs).astype(int) % (cols + 1)]
    color_brick = np.stack([0.55 + 0.15 * tone, 0.22 + 0.06 * tone, 0.16 + 0.04 * tone], axis=-1)
    color_brick *= (0.8 + 0.4 * rough)[..., None]
    color_mortar = np.stack([0.62, 0.60, 0.56])[None, None, :] * (0.85 + 0.3 * rough)[..., None]
    albedo = color_mortar * (1 - brick[..., None]) + color_brick * brick[..., None]
    save_rgb(ROOT / "bricks.png", albedo)
    height = brick * 0.8 + 0.2 * rough
    save_rgb(ROOT / "bricks_normal.png", normal_from_height(height, 6.0))


def stones_texture(size: int = 512) -> None:
    # Pietre: celule Voronoi periodice.
    count = 28
    pts = RNG.random((count, 2)) * size
    y, x = np.mgrid[0:size, 0:size]
    d1 = np.full((size, size), 1e9)
    d2 = np.full((size, size), 1e9)
    cell = np.zeros((size, size), dtype=int)
    for i, (px, py) in enumerate(pts):
        for ox in (-size, 0, size):
            for oy in (-size, 0, size):
                d = np.hypot(x - px - ox, y - py - oy)
                closer = d < d1
                d2 = np.where(closer, d1, np.minimum(d2, d))
                cell = np.where(closer, i, cell)
                d1 = np.where(closer, d, d1)
    border = np.clip((d2 - d1) / 6.0, 0.0, 1.0)
    tone = RNG.random(count)[cell]
    rough = tileable_noise(size, 1.5)
    base = (0.35 + 0.3 * tone) * (0.8 + 0.35 * rough) * (0.35 + 0.65 * border)
    save_rgb(ROOT / "stones.png", np.stack([base, base * 0.95, base * 0.88], axis=-1))


if __name__ == "__main__":
    # Ordinea apelurilor conteaza: toate folosesc acelasi generator aleator (RNG).
    terrain_textures()
    water_textures()
    night_sky()
    sand_texture()
    bricks_texture()
    stones_texture()
