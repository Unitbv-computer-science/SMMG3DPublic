#!/usr/bin/env python3
"""Extrage din Natural Earth (domeniu public) fisierele GeoJSON mici din resources/geo.

Sursa: https://github.com/nvkelso/natural-earth-vector/tree/master/geojson
  ne_110m_populated_places_simple.geojson  -> capitals.geojson (doar capitalele tarilor)
  ne_50m_admin_0_boundary_lines_land.geojson -> borders.geojson (granitele terestre)
  ne_110m_admin_0_countries.geojson        -> countries.geojson (contururile tarilor, cu nume)
  ne_10m_railroads.geojson                 -> railways_ro.geojson (caile ferate din zona Romaniei)

Utilizare: python tools/geo_subsets.py <folder cu fisierele Natural Earth> resources/geo
"""

from __future__ import annotations

import json
import sys
from pathlib import Path


def load(path: Path):
    return json.loads(path.read_text(encoding="utf-8"))


def save(path: Path, features, keep):
    out = {"type": "FeatureCollection", "features": []}
    for f in features:
        props = {k: f["properties"].get(k) for k in keep if k in f["properties"]}
        out["features"].append({"type": "Feature", "properties": props, "geometry": f["geometry"]})
    path.write_text(json.dumps(out, ensure_ascii=False, separators=(",", ":")), encoding="utf-8")
    print(f"{path}: {len(out['features'])} obiecte")


def inside_ro(geom) -> bool:
    def pts(c):
        if isinstance(c[0], (int, float)):
            yield c
        else:
            for x in c:
                yield from pts(x)

    return any(20.0 <= p[0] <= 30.0 and 43.5 <= p[1] <= 48.5 for p in pts(geom["coordinates"]))


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 1
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    places = load(src / "ne_110m_populated_places_simple.geojson")["features"]
    capitals = [f for f in places if "capital" in (f["properties"].get("featurecla") or "").lower()
                and f["properties"].get("adm0cap") in (1, 1.0)]
    save(dst / "capitals.geojson", capitals, ["name", "adm0name", "pop_max"])
    save(dst / "borders.geojson", load(src / "ne_50m_admin_0_boundary_lines_land.geojson")["features"], [])
    save(dst / "countries.geojson", load(src / "ne_110m_admin_0_countries.geojson")["features"],
         ["NAME", "NAME_LONG", "CONTINENT", "POP_EST"])
    rails = [f for f in load(src / "ne_10m_railroads.geojson")["features"] if inside_ro(f["geometry"])]
    save(dst / "railways_ro.geojson", rails, ["category"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
