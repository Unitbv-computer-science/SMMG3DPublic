# Sunete pentru proiecte

Sunete libere (CC0), aceleași pentru toate echipele. Se redau cu `smmg::audio` (miniaudio):
`AudioEngine::Play` pentru efecte scurte, `PlayAt` pentru efecte într-un punct din lume și `Sound` pentru
sunete în buclă (motor, vânt, ploaie, muzică). Exemplul `examples/resurse_demo` are muzică de fundal și un motor
care se aude după poziția camionului.

| Fișier | Sunet | Buclă | Sursă |
| --- | --- | --- | --- |
| `ambienta_oras.ogg` | ambianță de oraș (63 s) | da | Kenney, Starter Kit City Builder |
| `motor.ogg` | motor de mașină (schimbați turația cu `SetPitch`) | da | Kenney, Starter Kit Racing |
| `derapaj.ogg` | derapaj de roți | da | Landeplage, Starter Kit Racing |
| `impact.ogg` | ciocnire | nu | Kenney, Starter Kit Racing |
| `pasi.ogg` | pași | da | Kenney, Starter Kit FPS |
| `laser.ogg` | tragere cu laserul | nu | Kenney, Starter Kit FPS |
| `explozie.ogg` | explozie | nu | Kenney, Starter Kit FPS |
| `lovitura.ogg` | lovitură | nu | Kenney, Starter Kit FPS |
| `atac.ogg` | atac | nu | Kenney, Starter Kit FPS |
| `moneda.ogg`, `saritura.ogg`, `aterizare.ogg`, `spargere.ogg`, `cadere.ogg` | efecte de joc | nu | Kenney, Starter Kit 3D Platformer |
| `vant.ogg` | vânt cu rafale | da | generat |
| `ploaie.ogg` | ploaie | da | generat |
| `tunet.ogg` | tunet | nu | generat |
| `valuri.ogg` | valuri | da | generat |
| `bule.ogg` | bule sub apă | da | generat |
| `foc.ogg` | foc care trosnește | da | generat |
| `elice.ogg` | elice, dronă | da | generat |
| `sonar.ogg` | sonar | nu | generat |
| `pasari.ogg` | păsări | da | generat |
| `clopot.ogg` | clopot, semnal | nu | generat |
| `zumzet.ogg` | zumzet electric (motoare de roboți, lumini) | da | generat |
| `muzica_ambient.ogg` | muzică de fundal, patru acorduri | da | generat |
| `claxon.ogg` | claxon de mașină, două tonuri | nu | generat |

Sunetele „generat” sunt făcute cu `tools/make_sounds.py`. Sunetele Kenney sunt CC0
([Kenney Starter Kits](https://github.com/KenneyNL)).
