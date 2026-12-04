#!/usr/bin/env python3
"""Decupeaza o zona dintr-o placa SRTM (.hgt) in formatul cursului (.r16 + .txt).

Placile SRTM de 1" (3601 x 3601) se descarca gratuit, de exemplu:
  https://s3.amazonaws.com/elevation-tiles-prod/skadi/N45/N45E025.hgt.gz   (apoi gunzip)
  sau din USGS EarthExplorer / OpenTopography.

Utilizare:
  python tools/srtm_crop.py N45E025.hgt resources/geo/brasov --south 45.40 --north 45.80 \\
         --west 25.20 --east 25.85 --step 2

Rezulta resources/geo/brasov.r16 (int16 little-endian, randul 0 = nord) si brasov.txt (dimensiuni si limite),
citite in C++ cu smmg::geo::LoadSrtm("…/brasov.r16").
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

import numpy as np


def load_hgt(path: Path):
    data = np.fromfile(path, dtype=">i2")
    side = int(round(len(data) ** 0.5))
    if side * side != len(data):
        sys.exit(f"{path}: dimensiune neasteptata")
    m = re.match(r"([NS])(\d\d)([EW])(\d\d\d)", path.stem.upper())
    if not m:
        sys.exit(f"{path}: numele trebuie sa fie de forma N45E025.hgt")
    lat = int(m[2]) * (1 if m[1] == "N" else -1)
    lon = int(m[4]) * (1 if m[3] == "E" else -1)
    return data.reshape(side, side), lat, lon


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("hgt", type=Path)
    ap.add_argument("output", type=Path, help="calea fara extensie, de exemplu resources/geo/brasov")
    ap.add_argument("--south", type=float, required=True)
    ap.add_argument("--north", type=float, required=True)
    ap.add_argument("--west", type=float, required=True)
    ap.add_argument("--east", type=float, required=True)
    ap.add_argument("--step", type=int, default=1, help="pastreaza un esantion din 'step' (2 = aprox. 60 m)")
    args = ap.parse_args()

    grid, lat0, lon0 = load_hgt(args.hgt)
    side = grid.shape[0]
    d = 1.0 / (side - 1)
    c0 = int(np.floor((args.west - lon0) / d))
    c1 = int(np.ceil((args.east - lon0) / d))
    r0 = int(np.floor((lat0 + 1 - args.north) / d))
    r1 = int(np.ceil((lat0 + 1 - args.south) / d))
    c0, r0 = max(c0, 0), max(r0, 0)
    c1, r1 = min(c1, side - 1), min(r1, side - 1)
    crop = grid[r0 : r1 + 1 : args.step, c0 : c1 + 1 : args.step]
    rows, cols = crop.shape
    south = lat0 + 1 - (r0 + (rows - 1) * args.step) * d
    north = lat0 + 1 - r0 * d
    west = lon0 + c0 * d
    east = lon0 + (c0 + (cols - 1) * args.step) * d

    args.output.parent.mkdir(parents=True, exist_ok=True)
    crop.astype("<i2").tofile(args.output.with_suffix(".r16"))
    args.output.with_suffix(".txt").write_text(
        f"columns {cols}\nrows {rows}\nsouth {south:.8f}\nnorth {north:.8f}\nwest {west:.8f}\neast {east:.8f}\n"
        f"source SRTM 1 arc-second ({args.hgt.name}), NASA/USGS, domeniu public\n",
        encoding="utf-8",
    )
    valid = crop[crop > -32768]
    print(f"{args.output}: {cols} x {rows}, elevatie {valid.min()}..{valid.max()} m")
    return 0


if __name__ == "__main__":
    sys.exit(main())
