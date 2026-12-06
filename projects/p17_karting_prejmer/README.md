# Proiect 17 – Karting la Prejmer

Curse de karting pe pista de lângă Prejmer, cu adversari și cronometru.

**Nivel:** Mediu–mare. Face parte din **setul de bază** de 8 teme.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Traseul pistei (`Spline` închis) și mesh-ul ei, după imaginea satelitară sau OpenStreetMap, așezate pe teren.
2. Kart-ul din piese, cu roți care se rotesc și roțile din față care virează.
3. Fizică simplificată: accelerare, frânare, viraj, frecare.
4. Cameră în kart (cu volan) și cameră din exterior.
5. Bord: viteză, tur, cronometru.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Adversari care urmăresc traseul
- Coliziune cu parapetele
- Urme de frânare
- Noapte cu proiectoare
- Reluarea turului

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/brasov.r16` (SRTM) și `brasov_sat.jpg` (Sentinel-2) pentru zona Prejmer; traseul pistei se desenează după imagine sau se ia din OpenStreetMap (ODbL).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `Spline` (`ClosestDistance`, `FrameAt`): pista, turul, adversarii
- `geometry::Ribbon`, `Tube`: asfaltul și parapetele
- `geo::Crop`, `GeoToLocal`
- `hud::Gauge`, `hud::Label`

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p17_karting_prejmer.bat`, F5) sau din linia de comandă
(ținta `p17_karting_prejmer`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (simulare, control, coliziuni) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
