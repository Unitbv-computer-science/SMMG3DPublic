# Proiect 25 – Sistem meteo

Un modul de vreme care trece treptat de la o vreme la alta și care poate fi luat ca atare în alte proiecte:
ploaie, ninsoare, ceață, nori, fulgere, vânt și suprafețe ude, cu lumina, cerul și sunetele potrivite, plus o
prognoză generată automat pentru fiecare zi.

**Nivel:** Mediu.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** un peisaj cu copaci, iarbă și o casă, sub cerul a cărui vreme o controlează modulul.

## Cerințe minime

1. **Condiții meteorologice:** cer senin, cer înnorat, ploaie, ploaie torențială, furtună, ninsoare, ceață și vânt.
   Trecerea de la o vreme la alta se face treptat, nu instantaneu.
2. **Efecte vizuale:** stropi de ploaie, fulgi de zăpadă, particule de ceață, nori din particule, fulgere și
   suprafețe ude (mai închise la culoare și mai lucioase).
3. **Lumina și mediul:** vremea schimbă lumina și cerul: lumină puternică pe cer senin, lumină redusă pe ploaie,
   lumina bruscă a fulgerelor pe furtună.
4. **Audio:** sunete pentru vreme: ploaie, vânt, tunet, ambianță de iarnă, cu volumul după intensitate.
5. **Vântul:** mișcă cel puțin unul dintre copaci, iarbă, particule, nori sau alte obiecte.
6. **Fulgerele:** generate procedural (nu o animație gata făcută), la momente aleatoare.
7. **Panoul de control:** pauză, resetare, un slider pentru intensitatea vremii curente și un slider pentru
   tranziția de la o vreme la alta.
8. **Ciclul automat:** sistemul își generează singur o prognoză pentru o zi și o urmează fără intervenția
   utilizatorului. Prognoza nu trebuie să fie realistă, dar trebuie să fie plauzibilă (de exemplu ceață dimineața,
   furtuni vara după-amiaza, ninsoare doar când e frig).
9. **Performanță:** cel puțin 60 FPS la orice intensitate a vremii.

Modulul de vreme stă în fișiere separate (de exemplu `Vreme.h`, `Vreme.cpp` și shaderele lui), fără dependențe de
scena voastră, și are o interfață mică: proiectul gazdă îi dă timpul, ia de la el starea cerului și a suprafețelor
și îi cere să deseneze efectele. În README-ul proiectului arătați cum se folosește în alt proiect.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Bălți care se formează treptat pe locurile plane și pe care ploaia face cercuri
- Zăpadă care se depune pe fețele orientate în sus și se topește când se încălzește
- Curcubeu după ploaie, când soarele e jos și în spatele camerei
- Grindină care sare pe sol, cu sunetul ei
- Picături pe „obiectivul” camerei (efect de ecran) când camera privește în sus prin ploaie
- Ploaia care nu trece prin acoperișuri (o hartă de adâncime văzută de sus)
- Calendar cu anotimpuri: temperatura și prognoza depind de ziua din an

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/oras`: casele, garajul (șopronul), steagul.
- `resources/models/sat`: masă, bancă, butoaie; `resources/models/Lantern`: felinarul.
- `resources/sounds`: `ploaie.ogg`, `vant.ogg` (redat mai jos, sună ca vântul de iarnă), `tunet.ogg`, `pasari.ogg`.
- `resources/fonts/DejaVuSerif-ro.ttf`: font cu diacritice pentru interfață.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `fx::DayNightCycle` și `fx::SkyRenderer`: soarele, culorile cerului și lumina, pe care vremea le modifică (`SkyState`)
- `fx::CloudLayer`: nori din particule, cu `coverage`, `opacity` și `wind`
- `fx::ParticleSystem`: ceața, grindina, stropii care sar de pe sol
- `fx::SceneShader`: punctul de plecare pentru shader-ul de scenă cu suprafețe ude și zăpadă
- `geometry::Cone`, `Cylinder`, `Sphere`: copaci simpli; `Mesh::DrawInstanced` pentru mulți copaci și multă iarbă
- `ui::SimulationPanel`: pauza, resetarea și viteza simulării
- `audio::AudioEngine` și `audio::Sound` (`SetVolume`, `SetPitch`, `PlayAt`): sunete în buclă și sunete 3D

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

Sfat pentru performanță: zeci de mii de stropi nu au nevoie de un buffer de particule. Poziția fiecărui strop se
poate calcula în vertex shader din `gl_VertexID` și din timp, într-o cutie care se mută odată cu camera.

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: peisajul cu dealuri, casa, câțiva copaci, cerul cu nori
și sunetul vântului, cu un panou pentru oră și nori. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi
`build/vs/Solutii/p25_meteo.bat`, F5) sau din linia de comandă (ținta `p25_meteo`). Codul nou îl scrieți în
`starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (vremurile, tranziția, ploaia și ninsoarea) |
| 3 | S11 | Umbre, cer cu nori și soare, fulgerele, panoul, prognoza, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
