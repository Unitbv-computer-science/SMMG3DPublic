# Modele 3D pentru proiecte

Toate modelele de aici sunt libere și sunt aceleași pentru toate echipele. Se încarcă cu `smmg::Model` (Assimp),
cu texturile lor, și se desenează cu `fx::SceneShader::Draw(model, transform)` sau cu propriul shader
(`Model::ForEachPart` dă fiecare mesh cu materialul lui). Exemplul `examples/resurse_demo` le arată pe toate.

```cpp
smmg::Model house(smmg::paths::Resource("models/oras/building-small-a.glb"));
shader.Draw(house, glm::translate(glm::mat4(1.0f), position));
```

Dimensiunile diferă de la un model la altul (`BoundsMin()` și `BoundsMax()` dau cutia de încadrare): scalați
fiecare model la mărimea dorită în scenă.

| Folder | Conținut | Sursă și licență |
| --- | --- | --- |
| `oras/` | 5 clădiri mici, garaj, copaci (2 variante), fântână, stradă cu felinare, nor, steag, iarbă, cărămidă | Kenney, Starter Kit City Builder și Starter Kit 3D Platformer, CC0 |
| `vehicule/` | 4 camioane (roșu, verde, galben, mov) | Kenney, Starter Kit Racing, CC0 |
| `AntiqueCamera/` | aparat foto vechi pe trepied | Maximilian Kamps, CC0 (exemplele Khronos glTF) |
| `Avocado/` | avocado | Microsoft, CC0 (exemplele Khronos glTF) |
| `BarramundiFish/` | pește | Microsoft, CC0 (exemplele Khronos glTF) |
| `BoomBox/` | radiocasetofon | Microsoft, CC0 (exemplele Khronos glTF) |
| `CesiumMilkTruck/` | camion de lapte | Cesium, CC-BY 4.0 (exemplele Khronos glTF) |
| `Corset/` | corset (exponat) | Microsoft, CC0 (exemplele Khronos glTF) |
| `Fox/` | vulpe | PixelMannen (CC0), tomkranis (CC-BY 4.0), Asobo Studio și scurest (CC-BY 4.0) (exemplele Khronos glTF) |
| `Lantern/` | felinar | sbtron și Frank Galligan, CC0 (exemplele Khronos glTF) |
| `TrafficCone/` | conuri de marcaj pe asfalt | Rob Tuytel (CC0), hinndia (CC-BY 4.0) (exemplele Khronos glTF) |
| `WaterBottle/` | sticlă de apă | Microsoft, CC0 (exemplele Khronos glTF) |
| `satelit/` | satelit cu panouri solare și antenă | generat cu `tools/make_satellite.py`, CC0 |
| `helicopter/`, `tank/` | elicopter și tanc din piese | generate cu `tools/generate_models.py`, CC0 |
| `depozit/` | raft cu 4 niveluri, robot de depozit, cutie, palet, bandă transportoare | generate cu `tools/make_warehouse.py`, CC0 |
| `drona/` | dronă cu elice separate, pasăre cu aripi separate | generate cu `tools/make_drones.py`, CC0 |
| `lupta/` | infanterist, arcaș, călăreț și steag în două culori, săgeată | generate cu `tools/make_soldiers.py`, CC0 |
| `sat/` | săteni (hangiu, fierar, negustoreasă, strajer, bătrân), călător, masă, bancă, butoi, tarabă | generate cu `tools/make_villagers.py`, CC0 |

Surse: [Kenney Starter Kits](https://github.com/KenneyNL) și
[Khronos glTF Sample Assets](https://github.com/KhronosGroup/glTF-Sample-Assets). Din modelele Khronos s-au
păstrat doar geometria și textura de culoare (redusă la 512 sau 1024 de pixeli), ca să fie mici.

Modelele CC-BY 4.0 cer mențiunea autorului: dacă le folosiți, copiați rândul lor în `CREDITS.md` al proiectului.
