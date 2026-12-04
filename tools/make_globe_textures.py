#!/usr/bin/env python3
"""Genereaza texturile globului (resources/geo/earth_*.{jpg,png}) din dalele de elevatie "terrarium".

Dalele (elevatia uscatului si adancimea oceanelor, domeniu public, derivate din SRTM, GMTED si ETOPO) se iau de la:
  https://s3.amazonaws.com/elevation-tiles-prod/terrarium/3/{x}/{y}.png   pentru x, y = 0..7

Utilizare:
  python tools/make_globe_textures.py <folder cu 3_x_y.png> resources/geo

Rezulta, in proiectie echirectangulara (longitudine -180..180 pe orizontala, latitudine 90..-90 pe verticala):
  earth_color.jpg   culori dupa altitudine si adancime, cu umbrire de relief
  earth_normal.png  harta de normale (spatiul tangent: x spre est, y spre nord, z in sus)
  earth_height.png  elevatia, 128 = nivelul marii, 1 treapta = 40 m (de la -5080 m la +5080 m)
"""

from __future__ import annotations

import sys
from pathlib import Path

import numpy as np
from PIL import Image

ZOOM = 3
TILES = 2**ZOOM
WIDTH, HEIGHT = 2048, 1024


def mosaic(folder: Path) -> np.ndarray:
    size = 256 * TILES
    elev = np.zeros((size, size), dtype=np.float32)
    for x in range(TILES):
        for y in range(TILES):
            rgb = np.asarray(Image.open(folder / f"{ZOOM}_{x}_{y}.png").convert("RGB"), dtype=np.float32)
            e = rgb[..., 0] * 256.0 + rgb[..., 1] + rgb[..., 2] / 256.0 - 32768.0
            elev[y * 256 : (y + 1) * 256, x * 256 : (x + 1) * 256] = e
    return elev


def to_equirect(merc: np.ndarray) -> np.ndarray:
    size = merc.shape[0]
    lat = np.linspace(90, -90, HEIGHT, endpoint=False) - 90.0 / HEIGHT
    lon = np.linspace(-180, 180, WIDTH, endpoint=False) + 180.0 / WIDTH
    lat = np.clip(lat, -85.05, 85.05)
    phi = np.radians(lat)
    my = (1.0 - np.log(np.tan(np.pi / 4 + phi / 2)) / np.pi) / 2.0 * size
    mx = (lon + 180.0) / 360.0 * size
    yy = np.clip(my.astype(int), 0, size - 1)[:, None]
    xx = np.clip(mx.astype(int), 0, size - 1)[None, :]
    return merc[yy, xx]


def palette(e: np.ndarray, lat: np.ndarray, lon: np.ndarray) -> np.ndarray:
    land_stops = [(0, (0.20, 0.42, 0.20)), (300, (0.42, 0.55, 0.26)), (800, (0.72, 0.68, 0.40)),
                  (1600, (0.55, 0.40, 0.25)), (3000, (0.50, 0.45, 0.42)), (4500, (0.95, 0.95, 0.97))]
    sea_stops = [(-6000, (0.02, 0.06, 0.22)), (-3000, (0.04, 0.14, 0.38)), (-200, (0.10, 0.32, 0.58)),
                 (0, (0.20, 0.48, 0.70))]
    out = np.zeros(e.shape + (3,), dtype=np.float32)
    for stops, mask in ((land_stops, e >= 0), (sea_stops, e < 0)):
        xs = [s[0] for s in stops]
        for c in range(3):
            ys = [s[1][c] for s in stops]
            out[..., c] = np.where(mask, np.interp(e, xs, ys), out[..., c])
    snow = np.array((0.93, 0.95, 0.98), dtype=np.float32)
    tundra = np.array((0.55, 0.58, 0.52), dtype=np.float32)
    land = e >= 0
    # Tundra spre nord, trecere lina intre 58 si 72 de grade.
    t = np.clip((np.abs(lat) - 58.0) / 14.0, 0.0, 1.0)[..., None] * land[..., None]
    out = out * (1 - t) + tundra * t
    # Calotele glaciare: Groenlanda, Antarctica si zonele polare (unde dalele nu au date, peste 84 de grade).
    greenland = (lat > 59) & (lon > -75) & (lon < -10) & (e > 150)
    ice = greenland | ((lat < -60) & land) | (np.abs(lat) > 84) | ((lat > 75) & land)
    out[ice] = snow
    return out


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 1
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    dst.mkdir(parents=True, exist_ok=True)
    e = to_equirect(mosaic(src))
    lat = np.linspace(90, -90, HEIGHT)[:, None] * np.ones((1, WIDTH))
    lon = np.linspace(-180, 180, WIDTH)[None, :] * np.ones((HEIGHT, 1))

    # Gradientul in metri: un pixel are 40075 km / WIDTH pe orizontala (la ecuator) si 20000 km / HEIGHT pe verticala.
    px_ns = 20_000_000.0 / HEIGHT
    px_ew = np.maximum(40_075_000.0 / WIDTH * np.cos(np.radians(lat)), 1000.0)
    land = np.maximum(e, 0.0)
    dx = (np.roll(land, -1, axis=1) - np.roll(land, 1, axis=1)) / (2 * px_ew)
    dy = (np.roll(land, 1, axis=0) - np.roll(land, -1, axis=0)) / (2 * px_ns)  # spre nord
    exaggeration = 40.0
    n = np.stack([-dx * exaggeration, -dy * exaggeration, np.ones_like(dx)], axis=-1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    n[np.abs(lat) > 82] = (0.0, 0.0, 1.0)  # dalele nu acopera polii: suprafata neteda

    light = np.array([-0.5, 0.5, 0.7])
    light /= np.linalg.norm(light)
    shade = np.clip(n @ light, 0.0, 1.0)
    color = palette(e, lat, lon) * (0.55 + 0.6 * shade[..., None])
    Image.fromarray((np.clip(color, 0, 1) * 255).astype(np.uint8)).save(dst / "earth_color.jpg", quality=88)
    Image.fromarray(((n * 0.5 + 0.5) * 255).astype(np.uint8)).save(dst / "earth_normal.png")
    h = np.clip(128 + e / 40.0, 0, 255).astype(np.uint8)
    Image.fromarray(h).save(dst / "earth_height.png")
    print(f"{dst}: earth_color.jpg, earth_normal.png, earth_height.png ({WIDTH} x {HEIGHT})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
