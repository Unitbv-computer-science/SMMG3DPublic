#!/usr/bin/env python3
"""Decupeaza o imagine satelitara Sentinel-2 pe limitele unui decupaj SRTM (pentru a o "drapa" peste teren).

Imaginile Sentinel-2 (programul Copernicus al UE) sunt gratuite si libere, cu mentionarea sursei:
"Contine date Copernicus Sentinel modificate [anul]". Produsul folosit este TCI (culori naturale, 10 m/pixel),
de exemplu din arhiva publica AWS:
  https://sentinel-cogs.s3.us-west-2.amazonaws.com/sentinel-s2-l2a-cogs/35/T/LL/2024/7/S2A_35TLL_20240731_0_L2A/TCI.tif
(placa 35TLL acopera Brasovul; JSON-ul produsului da acoperirea cu nori, 'eo:cloud_cover').

Utilizare:
  python tools/sentinel_drape.py TCI.tif 35 300000 5100000 resources/geo/tampa_postavaru.txt \\
         resources/geo/tampa_postavaru_sat.jpg --width 1536

Argumentele 35 300000 5100000 sunt zona UTM si coltul stanga-sus al placii (din 'proj:transform').
Imaginea rezultata are nordul sus si acopera exact limitele din fisierul .txt; in C++ se incarca cu
flipVertically = false, ca sa se potriveasca cu coordonatele de textura din smmg::geometry::Terrain.
"""

from __future__ import annotations

import argparse
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image


def latlon_to_utm(lat, lon, zone):
    """Proiectia UTM pe elipsoidul WGS84 (formulele lui Snyder)."""
    a = 6378137.0
    f = 1 / 298.257223563
    e2 = f * (2 - f)
    ep2 = e2 / (1 - e2)
    k0 = 0.9996
    lon0 = math.radians((zone - 1) * 6 - 180 + 3)
    phi = np.radians(lat)
    lam = np.radians(lon)
    n = a / np.sqrt(1 - e2 * np.sin(phi) ** 2)
    t = np.tan(phi) ** 2
    c = ep2 * np.cos(phi) ** 2
    aa = np.cos(phi) * (lam - lon0)
    m = a * ((1 - e2 / 4 - 3 * e2**2 / 64 - 5 * e2**3 / 256) * phi
             - (3 * e2 / 8 + 3 * e2**2 / 32 + 45 * e2**3 / 1024) * np.sin(2 * phi)
             + (15 * e2**2 / 256 + 45 * e2**3 / 1024) * np.sin(4 * phi)
             - (35 * e2**3 / 3072) * np.sin(6 * phi))
    x = k0 * n * (aa + (1 - t + c) * aa**3 / 6 + (5 - 18 * t + t**2 + 72 * c - 58 * ep2) * aa**5 / 120) + 500000.0
    y = k0 * (m + n * np.tan(phi) * (aa**2 / 2 + (5 - t + 9 * c + 4 * c**2) * aa**4 / 24
                                    + (61 - 58 * t + t**2 + 600 * c - 330 * ep2) * aa**6 / 720))
    return x, y


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tci", type=Path)
    ap.add_argument("zone", type=int)
    ap.add_argument("x0", type=float)
    ap.add_argument("y0", type=float)
    ap.add_argument("bounds", type=Path, help="fisierul .txt al decupajului SRTM")
    ap.add_argument("output", type=Path)
    ap.add_argument("--width", type=int, default=1536)
    ap.add_argument("--pixel", type=float, default=10.0)
    args = ap.parse_args()

    meta = dict(line.split(None, 1) for line in args.bounds.read_text(encoding="utf-8").splitlines() if line.strip())
    south, north, west, east = (float(meta[k]) for k in ("south", "north", "west", "east"))
    lat_c = 0.5 * (south + north)
    aspect = (north - south) / ((east - west) * math.cos(math.radians(lat_c)))
    width = args.width
    height = int(round(width * aspect))

    Image.MAX_IMAGE_PIXELS = None
    tci = np.asarray(Image.open(args.tci).convert("RGB"))
    lat = np.linspace(north, south, height)[:, None] * np.ones((1, width))
    lon = np.linspace(west, east, width)[None, :] * np.ones((height, 1))
    x, y = latlon_to_utm(lat, lon, args.zone)
    col = np.clip(((x - args.x0) / args.pixel).astype(int), 0, tci.shape[1] - 1)
    row = np.clip(((args.y0 - y) / args.pixel).astype(int), 0, tci.shape[0] - 1)
    out = tci[row, col]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    Image.fromarray(out).save(args.output, quality=90)
    print(f"{args.output}: {width} x {height}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
