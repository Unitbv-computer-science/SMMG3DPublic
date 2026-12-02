#!/usr/bin/env python3
"""Genereaza modelele OBJ simple folosite in laboratorul 7 (graf de scena).

Fiecare piesa mobila este un fisier separat, cu originea in punctul ei de rotatie:
  resources/models/helicopter/{body,rotor,tail_rotor}.obj   elicopter
  resources/models/tank/{hull,turret}.obj                   tanc
Materialele (culori Kd/Ks) sunt in fisierele .mtl de langa ele. Modelele sunt
construite din cutii, cilindri si elipsoizi, deci nu au restrictii de licenta.

Utilizare:  python tools/generate_models.py
"""

import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent / "resources" / "models"


class ObjBuilder:
    def __init__(self) -> None:
        self.v: list[tuple[float, float, float]] = []
        self.vn: list[tuple[float, float, float]] = []
        self.groups: list[tuple[str, list[str]]] = []

    def _face(self, material: str, verts: list[tuple], normals: list[tuple]) -> None:
        base_v, base_n = len(self.v) + 1, len(self.vn) + 1
        self.v.extend(verts)
        self.vn.extend(normals)
        idx = " ".join(f"{base_v + i}//{base_n + i}" for i in range(len(verts)))
        if not self.groups or self.groups[-1][0] != material:
            self.groups.append((material, []))
        self.groups[-1][1].append("f " + idx)

    def box(self, material: str, center, size) -> None:
        cx, cy, cz = center
        hx, hy, hz = (s / 2 for s in size)
        faces = [
            ((1, 0, 0), [(hx, -hy, hz), (hx, -hy, -hz), (hx, hy, -hz), (hx, hy, hz)]),
            ((-1, 0, 0), [(-hx, -hy, -hz), (-hx, -hy, hz), (-hx, hy, hz), (-hx, hy, -hz)]),
            ((0, 1, 0), [(-hx, hy, hz), (hx, hy, hz), (hx, hy, -hz), (-hx, hy, -hz)]),
            ((0, -1, 0), [(-hx, -hy, -hz), (hx, -hy, -hz), (hx, -hy, hz), (-hx, -hy, hz)]),
            ((0, 0, 1), [(-hx, -hy, hz), (hx, -hy, hz), (hx, hy, hz), (-hx, hy, hz)]),
            ((0, 0, -1), [(hx, -hy, -hz), (-hx, -hy, -hz), (-hx, hy, -hz), (hx, hy, -hz)]),
        ]
        for n, quad in faces:
            self._face(material, [(cx + x, cy + y, cz + z) for x, y, z in quad], [n] * 4)

    def cylinder(self, material: str, center, radius: float, length: float, axis: str, segments: int = 24) -> None:
        def place(a: float, r: float, t: float):
            # a = unghiul in jurul axei, t = pozitia de-a lungul axei
            u, w = r * math.cos(a), r * math.sin(a)
            p = {"x": (t, u, w), "y": (u, t, w), "z": (u, w, t)}[axis]
            return tuple(c + o for c, o in zip(center, p))

        def direction(a: float):
            u, w = math.cos(a), math.sin(a)
            return {"x": (0, u, w), "y": (u, 0, w), "z": (u, w, 0)}[axis]

        h = length / 2
        along = {"x": (1, 0, 0), "y": (0, 1, 0), "z": (0, 0, 1)}[axis]
        back = tuple(-c for c in along)
        for i in range(segments):
            a0, a1 = 2 * math.pi * i / segments, 2 * math.pi * (i + 1) / segments
            side = [place(a0, radius, -h), place(a0, radius, h), place(a1, radius, h), place(a1, radius, -h)]
            n = [direction(a0), direction(a0), direction(a1), direction(a1)]
            if axis == "y":  # pastram ordinea trigonometrica privita din exterior
                side.reverse()
                n.reverse()
            self._face(material, side, n)
            top = [place(0, 0, h), place(a0, radius, h), place(a1, radius, h)]
            bottom = [place(0, 0, -h), place(a1, radius, -h), place(a0, radius, -h)]
            if axis == "y":
                top.reverse()
                bottom.reverse()
            self._face(material, top, [along] * 3)
            self._face(material, bottom, [back] * 3)

    def ellipsoid(self, material: str, center, radii, slices: int = 24, stacks: int = 12) -> None:
        def point(i: int, j: int):
            theta = math.pi * j / stacks
            phi = 2 * math.pi * i / slices
            d = (math.sin(theta) * math.cos(phi), math.cos(theta), math.sin(theta) * math.sin(phi))
            p = tuple(c + r * k for c, r, k in zip(center, radii, d))
            n = tuple(k / r for k, r in zip(d, radii))
            length = math.sqrt(sum(c * c for c in n)) or 1.0
            return p, tuple(c / length for c in n)

        for j in range(stacks):
            for i in range(slices):
                corners = [point(i, j), point(i, j + 1), point(i + 1, j + 1), point(i + 1, j)]
                corners.reverse()
                self._face(material, [c[0] for c in corners], [c[1] for c in corners])

    def save(self, path: Path, mtl_name: str) -> None:
        path.parent.mkdir(parents=True, exist_ok=True)
        lines = ["# Generat de tools/generate_models.py", f"mtllib {mtl_name}"]
        lines += [f"v {x:.4f} {y:.4f} {z:.4f}" for x, y, z in self.v]
        lines += [f"vn {x:.4f} {y:.4f} {z:.4f}" for x, y, z in self.vn]
        for material, faces in self.groups:
            lines.append(f"usemtl {material}")
            lines += faces
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        print("scris", path.relative_to(ROOT.parent.parent))


def write_mtl(path: Path, materials: dict[str, tuple]) -> None:
    lines = ["# Generat de tools/generate_models.py"]
    for name, (kd, ks, ns) in materials.items():
        lines += [f"newmtl {name}", "Ka 0.1 0.1 0.1", "Kd {:.3f} {:.3f} {:.3f}".format(*kd),
                  "Ks {:.3f} {:.3f} {:.3f}".format(*ks), f"Ns {ns}", ""]
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines), encoding="utf-8")


def helicopter() -> None:
    folder = ROOT / "helicopter"
    write_mtl(folder / "helicopter.mtl", {
        "paint": ((0.75, 0.15, 0.12), (0.6, 0.6, 0.6), 64),
        "glass": ((0.25, 0.45, 0.6), (0.9, 0.9, 0.9), 128),
        "metal": ((0.25, 0.25, 0.27), (0.5, 0.5, 0.5), 32),
    })
    # Corpul: originea la baza patinelor, fata spre -Z.
    body = ObjBuilder()
    body.ellipsoid("paint", (0, 1.0, 0), (0.75, 0.65, 1.3))
    body.ellipsoid("glass", (0, 1.15, -0.75), (0.55, 0.45, 0.6))
    body.box("paint", (0, 1.15, 1.9), (0.22, 0.22, 2.2))          # coada
    body.box("paint", (0, 1.45, 2.85), (0.08, 0.6, 0.35))         # deriva
    body.cylinder("metal", (0, 1.75, 0), 0.08, 0.3, "y")          # axul rotorului
    for x in (-0.55, 0.55):
        body.box("metal", (x, 0.05, 0), (0.08, 0.08, 2.0))        # patine
        body.box("metal", (x * 0.8, 0.3, -0.5), (0.06, 0.5, 0.06))
        body.box("metal", (x * 0.8, 0.3, 0.5), (0.06, 0.5, 0.06))
    body.save(folder / "body.obj", "helicopter.mtl")

    # Rotorul principal: originea pe axul de rotatie (in corp, la (0, 1.9, 0)).
    rotor = ObjBuilder()
    rotor.cylinder("metal", (0, 0, 0), 0.14, 0.12, "y")
    rotor.box("metal", (0, 0, 0), (4.6, 0.03, 0.2))
    rotor.box("metal", (0, 0, 0), (0.2, 0.03, 4.6))
    rotor.save(folder / "rotor.obj", "helicopter.mtl")

    # Rotorul de coada: originea pe axul lui (in corp, la (0.15, 1.45, 2.95)), rotatie in jurul OX.
    tail = ObjBuilder()
    tail.cylinder("metal", (0, 0, 0), 0.06, 0.1, "x")
    tail.box("metal", (0, 0, 0), (0.03, 0.9, 0.1))
    tail.box("metal", (0, 0, 0), (0.03, 0.1, 0.9))
    tail.save(folder / "tail_rotor.obj", "helicopter.mtl")


def tank() -> None:
    folder = ROOT / "tank"
    write_mtl(folder / "tank.mtl", {
        "camo": ((0.3, 0.38, 0.2), (0.2, 0.2, 0.2), 16),
        "tracks": ((0.12, 0.12, 0.12), (0.1, 0.1, 0.1), 8),
        "metal": ((0.35, 0.35, 0.35), (0.5, 0.5, 0.5), 32),
    })
    # Sasiul: originea pe sol, in centru, fata spre -Z.
    hull = ObjBuilder()
    hull.box("camo", (0, 0.55, 0), (1.6, 0.45, 2.6))
    for x in (-0.95, 0.95):
        hull.box("tracks", (x, 0.35, 0), (0.4, 0.6, 2.9))
        for z in (-1.0, -0.33, 0.33, 1.0):
            hull.cylinder("metal", (x * 1.13, 0.32, z), 0.22, 0.06, "x")
    hull.save(folder / "hull.obj", "tank.mtl")

    # Turela: originea pe axul de rotatie (pe sasiu, la (0, 0.78, 0.1)), tunul spre -Z.
    turret = ObjBuilder()
    turret.cylinder("camo", (0, 0.2, 0), 0.6, 0.4, "y")
    turret.box("camo", (0, 0.22, 0.35), (0.9, 0.3, 0.6))
    turret.cylinder("metal", (0, 0.22, -1.1), 0.07, 1.6, "z")
    turret.save(folder / "turret.obj", "tank.mtl")


if __name__ == "__main__":
    helicopter()
    tank()
