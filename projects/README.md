# Teme de proiect

26 de teme, toate pe engine-ul cursului (C++, OpenGL 4.6). Fiecare temă are în folderul ei o fișă (`README.md`) cu
datele, ce oferă engine-ul și etapele, plus un schelet (`starter/`) care se compilează și rulează din prima.
Regulile (echipe, fork, licențe, etape, compilare, kit-ul din engine) sunt în
[docs/proiecte.md](../docs/proiecte.md).

## Cerințe comune tuturor proiectelor

Fiecare proiect, indiferent de temă, trebuie să conțină:

1. **Cameră 3D** controlată de utilizator: liberă, la persoana a treia sau la persoana întâi.
2. **Mesh-uri încărcate din fișiere** (OBJ, glTF sau FBX, cu Assimp), **cu texturi**. Obiectele generate din cod nu
   înlocuiesc această cerință.
3. **Cel puțin o sursă de lumină**, cu modelul de iluminare scris în shader.
4. **Umbrele obiectelor 3D**, calculate în shadere (shadow mapping, ca la laboratorul 8).
5. **Cer cu nori și soare** pentru proiectele cu spații deschise. Excepții: temele de interior (11 Muzeu,
   12 Acvariu, 22 Depozit) și cele din spațiu (5 Spațiu: soarele ca sursă de lumină; 18 Globul: nori pe glob).
6. **Sunet**: ambianță sau muzică de fundal și sunete legate de evenimentele din scenă (motor, coliziune, pași,
   ploaie). Sunetele 3D, cu volumul după distanță, contează ca funcționalitate în plus.
7. **Rulare fluentă**: cel puțin 60 FPS pe calculatoarele din laborator, la scena din cerințele temei.

Modele, texturi și sunete libere, aceleași pentru toate echipele, sunt în `resources/models` și `resources/sounds`.

## Criterii de evaluare

| Criteriu | Ce se evaluează | Pondere |
| --- | --- | --- |
| 1. Număr de funcționalități 3D utilizate | Cerințele comune 1–7, plus tehnicile din curs folosite în plus: instanțiere, particule, post-procesare, normal mapping, LOD, apă, skybox, sunet 3D | 1/6 |
| 2. Comunicare | Prezentarea finală, README-ul echipei, demo-urile de la etape, răspunsurile la întrebări | 1/6 |
| 3. Inovație | Extensiile alese și ideile proprii peste cerințele temei | 1/6 |
| 4. Lucru în echipă | Commit-urile fiecărui membru, împărțirea extensiilor (una pentru fiecare membru), rolul căpitanului | 1/6 |
| 5. Calitate/Acuratețe | Codul (organizat, fără erori OpenGL), corectitudinea simulării, fidelitatea față de locul real acolo unde tema o cere | 1/6 |
| 6. Focalizare pe rezultate | Etapele respectate (S5, S8, S11), cerințele temei terminate, proiect care rulează la predare | 1/6 |

Fiecare criteriu se notează cu 0 (lipsește), 1 (parțial), 2 (complet) sau 3 (peste cerințe). Nota proiectului este
media celor șase criterii, adusă la 10. Proiectul reprezintă 40% din nota finală.

## Lista temelor

| Nr. | Temă | Nivel | Set de bază | Folder |
| --- | --- | --- | --- | --- |
| 1 | [Zbor cu avionul](#1-zbor-cu-avionul) | Mare | da | [`p01_zbor_avion`](p01_zbor_avion/README.md) |
| 2 | [Relief SRTM colorat după altitudine](#2-relief-srtm-colorat-după-altitudine) | Mic–mediu | da | [`p02_relief_srtm`](p02_relief_srtm/README.md) |
| 3 | [Submarin](#3-submarin) | Mare | da | [`p03_submarin`](p03_submarin/README.md) |
| 4 | [Relief real Brașov cu textură satelitară](#4-relief-real-brașov-cu-textură-satelitară) | Mediu |  | [`p04_brasov_satelit`](p04_brasov_satelit/README.md) |
| 5 | [Scene din „Războiul stelelor” (inspirat)](#5-scene-din-războiul-stelelor-inspirat) | Mediu |  | [`p05_spatiu`](p05_spatiu/README.md) |
| 6 | [Ocean, Titanic și iceberg](#6-ocean-titanic-și-iceberg) | Mediu–mare |  | [`p06_ocean_iceberg`](p06_ocean_iceberg/README.md) |
| 7 | [Scene din „Stăpânul Inelelor” (inspirat)](#7-scene-din-stăpânul-inelelor-inspirat) | Mediu |  | [`p07_tinut_fantastic`](p07_tinut_fantastic/README.md) |
| 8 | [Oraș: București sau Brașov](#8-oraș-bucurești-sau-brașov) | Mediu–mare | da | [`p08_oras`](p08_oras/README.md) |
| 9 | [Aeroportul Otopeni](#9-aeroportul-otopeni) | Mediu |  | [`p09_aeroport_otopeni`](p09_aeroport_otopeni/README.md) |
| 10 | [Trenul București–Brașov](#10-trenul-bucureștibrașov) | Mare | da | [`p10_tren`](p10_tren/README.md) |
| 11 | [Muzeu sau grădină zoologică](#11-muzeu-sau-grădină-zoologică) | Mediu |  | [`p11_muzeu`](p11_muzeu/README.md) |
| 12 | [Acvariu](#12-acvariu) | Mic–mediu | da | [`p12_acvariu`](p12_acvariu/README.md) |
| 13 | [Relief Bran–Fundata din SRTM](#13-relief-branfundata-din-srtm) | Mediu |  | [`p13_bran_fundata`](p13_bran_fundata/README.md) |
| 14 | [Tancodrom](#14-tancodrom) | Mare |  | [`p14_tancodrom`](p14_tancodrom/README.md) |
| 15 | [Oraș în stil Barbie Land (inspirat)](#15-oraș-în-stil-barbie-land-inspirat) | Mic–mediu |  | [`p15_oras_pastel`](p15_oras_pastel/README.md) |
| 16 | [Oraș antic: Atena, Roma sau Pompei](#16-oraș-antic-atena-roma-sau-pompei) | Mediu |  | [`p16_cetate_antica`](p16_cetate_antica/README.md) |
| 17 | [Karting la Prejmer](#17-karting-la-prejmer) | Mediu–mare | da | [`p17_karting_prejmer`](p17_karting_prejmer/README.md) |
| 18 | [Globul Pământului](#18-globul-pământului) | Mediu | da | [`p18_globul`](p18_globul/README.md) |
| 19 | [Simulator de trafic](#19-simulator-de-trafic) | Mediu |  | [`p19_trafic`](p19_trafic/README.md) |
| 20 | [Generator de planete](#20-generator-de-planete) | Mare |  | [`p20_planete`](p20_planete/README.md) |
| 21 | [Misiuni de drone](#21-misiuni-de-drone) | Mare |  | [`p21_drone`](p21_drone/README.md) |
| 22 | [Depozit inteligent](#22-depozit-inteligent) | Mediu |  | [`p22_depozit`](p22_depozit/README.md) |
| 23 | [Recrearea luptelor istorice](#23-recrearea-luptelor-istorice) | Mare |  | [`p23_lupte_istorice`](p23_lupte_istorice/README.md) |
| 24 | [Modul de dialog](#24-modul-de-dialog) | Mediu |  | [`p24_dialog`](p24_dialog/README.md) |
| 25 | [Sistem meteo](#25-sistem-meteo) | Mediu |  | [`p25_meteo`](p25_meteo/README.md) |
| 26 | [Hartă dinamică](#26-hartă-dinamică) | Mediu |  | [`p26_harta`](p26_harta/README.md) |

## Temele

### 1. Zbor cu avionul

Un avion mic decolează de pe aeroportul Brașov–Ghimbav, survolează Țara Bârsei și aterizează înapoi pe pistă. Relieful e cel real, din SRTM.

**Cerințe:**

1. Teren SRTM pentru zona aeroportului Ghimbav (`geo/brasov.r16`), cu pista (terenul nivelat sub ea), turnul de control și cel puțin 2 hangare.
2. Avionul construit din piese (fuselaj, aripi, ampenaj), cu elicea care se rotește după turație.
3. Zbor simplificat: viteză, tangaj, ruliu și girare. Avionul decolează, survolează zona și aterizează pe pistă.
4. Cameră în cockpit și cameră din exterior, comutate cu o tastă.
5. Zi și noapte, cu nori.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Lumini de pistă noaptea
- HUD cu altitudine, viteză și atitudine
- Ceață care depinde de altitudine
- Detectarea prăbușirii și resetarea zborului
- Vreme schimbătoare: ploaie, ceață sau vânt care împinge avionul

### 2. Relief SRTM colorat după altitudine

Harta în relief a unei zone reale, colorată ca o hartă fizică: albastru jos, apoi verde, galben, maro și alb pe vârfuri.

**Cerințe:**

1. Încărcarea unui fișier SRTM: un `.hgt` întreg (de exemplu `N45E025.hgt`) și decupajele din `resources/geo`. Mesh cu normale și iluminare.
2. Gradient albastru – verde – galben – maro – alb după altitudine, calculat în fragment shader.
3. Pragurile și culorile gradientului reglabile din ImGui.
4. Cameră de mers (la înălțimea ochilor) și de zbor, care nu coboară niciodată sub teren.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Curbe de nivel în shader
- Minimap 2D
- LOD
- Lac sau mare la cota 0
- Mai multe tile-uri SRTM lipite

### 3. Submarin

Un submarin navighează la suprafața oceanului, se scufundă și explorează fundul mării, apoi revine la suprafață.

**Cerințe:**

1. Ocean cu valuri, desenat cu un shader propriu (ca la laboratorul 12), pe o grilă care urmărește camera.
2. Submarinul construit din piese, cu elicea animată.
3. Comenzi pentru motor, cârmă, scufundare și ieșire la suprafață.
4. Sub apă: ceață albastră, iar lumina scade cu adâncimea.
5. Deasupra apei: zi și noapte, cu nori.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Periscop (randare în textură)
- Sonar pe HUD
- Bule
- Fundul mării dintr-un heightmap
- Faruri spot noaptea
- Caustici

### 4. Relief real Brașov cu textură satelitară

Brașovul, Tâmpa și Postăvaru din SRTM, cu imaginea satelitară Sentinel-2 drapată peste relief.

**Cerințe:**

1. Terenul SRTM pentru Brașov, Tâmpa și Postăvaru (`geo/tampa_postavaru.r16`), cu iluminare.
2. Imaginea satelitară (`geo/tampa_postavaru_sat.jpg`) drapată pe teren, cu coordonatele de textură calculate din latitudine și longitudine. Tâmpa și Piața Sfatului trebuie să ajungă unde sunt în realitate.
3. Coliziunea camerei cu terenul, în mers pe jos și în zbor.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Etichete pentru punctele de interes
- Telecabina de pe Tâmpa animată pe cablu
- Zi și noapte
- LOD
- Ceață

### 5. Scene din „Războiul stelelor” (inspirat)

O bătălie în spațiu: nave de vânătoare printr-un câmp de asteroizi, o navă mare și lasere care strălucesc.

**Cerințe:**

1. Spațiu cu stele, o planetă și un soare.
2. Cel puțin 2 nave cu piese mobile (de exemplu aripi care se deschid, turele care se rotesc). Nava jucătorului este controlată cu cuaternioni, iar o cameră o urmărește.
3. Câmp de asteroizi desenat instanțiat (`glDrawElementsInstanced`).
4. Lasere strălucitoare cu bloom: scena randată într-un framebuffer RGBA16F, extragerea zonelor luminoase, blur, compunere.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Salt în hiperspațiu (post-procesare)
- Coliziune laser – asteroid
- Planetă cu atmosferă
- Nave inamice care atacă

### 6. Ocean, Titanic și iceberg

Un pachebot traversează oceanul noaptea și se apropie de un aisberg.

**Cerințe:**

1. Ocean cu valuri, reflexie și Fresnel.
2. Nava (corp, punți, 4 coșuri, catarge), care înaintează și se leagănă pe valuri.
3. Aisbergul, cu partea de sub apă vizibilă. Camera poate fi deasupra și sub apă.
4. Noapte cu stele și luminile navei (hublouri, felinare).

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Fum din coșuri
- Înclinarea și scufundarea navei, animate
- Ceață
- Spumă pe creste
- Bărci de salvare

### 7. Scene din „Stăpânul Inelelor” (inspirat)

Un ținut fantastic cu două fețe: o vale verde cu un sat și un ținut vulcanic cu un râu de lavă.

**Cerințe:**

1. Teren cu doi biomi (de exemplu dealuri verzi și câmpii vulcanice), cu culori diferite.
2. Cel puțin 5 modele diferite, așezate pe teren (case, copaci, un turn, un pod etc.).
3. Lavă sau foc emisiv, animat cu un shader propriu.
4. Cer cu ciclu zi–noapte și nori.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Particule de cenușă și scântei
- Râu cu apă
- Ceață
- Turn cu lumină pulsatorie

### 8. Oraș: București sau Brașov

O plimbare prin Piața Sfatului din Brașov (sau în jurul Palatului Parlamentului), ziua și noaptea.

**Cerințe:**

1. Clădirea principală (Casa Sfatului sau Palatul Parlamentului) și încă o clădire reprezentativă (de exemplu Biserica Neagră).
2. Casele din jurul pieței, cu fațade texturate.
3. Cameră de pieton (la înălțimea ochilor) cu coliziune cu clădirile.
4. Zi și noapte, cu iluminat stradal.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Clădiri generate din contururile OpenStreetMap
- Mașini și pietoni pe trasee
- Reflexii în geamuri
- Semafoare și mașini care respectă prioritatea de dreapta

### 9. Aeroportul Otopeni

Aeroportul Henri Coandă, cu avioane care rulează spre pistă și decolează.

**Cerințe:**

1. Piste și căi de rulare cu marcaje.
2. Turn de control, hangare, terminal.
3. Un avion care rulează pe un traseu (`Spline`).
4. Cameră liberă și cameră din turn.
5. Lumini de pistă noaptea.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Decolare pe traseu spline
- Vehicule de sol
- Ceață cu vizibilitate reglabilă
- Ecran radar

### 10. Trenul București–Brașov

Un tren pe Valea Prahovei, între Predeal și Brașov, pe relieful real.

**Cerințe:**

1. Calea ferată pe un traseu spline peste teren (de exemplu Predeal – Brașov): șine, traverse, terasament, cu panta netezită.
2. Locomotiva și vagoanele, care urmăresc traseul.
3. Cameră în cabină, în vagon și din exterior.
4. Panoul mecanicului: manetă de tracțiune, frână, vitezometru.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Tuneluri
- Gări (Sinaia, Predeal)
- Farul locomotivei noaptea
- Ploaie sau zăpadă
- Semnale feroviare

### 11. Muzeu sau grădină zoologică

O vizită la persoana întâi printr-un muzeu cu mai multe săli.

**Cerințe:**

1. Interior cu cel puțin 3 săli legate prin uși.
2. Exponate pe socluri și vitrine transparente (blending, sortare de la spate la față).
3. Plimbare la persoana întâi, cu coliziune cu pereții.
4. Spoturi pe exponate.
5. Eticheta fiecărui exponat.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Animație de aripi sau de mers prin graf de scenă
- Tur ghidat pe un traseu
- Podea lucioasă cu reflexii
- Variantă: muzeu în aer liber, pe teren
- Hartă a muzeului cu zonele nevizitate ascunse (fog of war)

### 12. Acvariu

Un acvariu cu pești care înoată în banc printre plante și pietre.

**Cerințe:**

1. Cutie de sticlă transparentă (desenată ultima, cu blending, fără scriere în depth buffer).
2. Apă cu ceață în interior.
3. Cel puțin 20 de pești desenați instanțiat, care înoată; corpul se unduiește în vertex shader.
4. Plante care se leagănă și pietre.
5. Bule.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Banc de pești (boids)
- Caustici pe fund
- Refracție prin sticlă
- Peștii ocolesc pereții
- Hrănire interactivă

### 13. Relief Bran–Fundata din SRTM

Culoarul Rucăr–Bran, cu Branul, Fundata și Pasul Giuvala, și castelul pe poziția lui reală.

**Cerințe:**

1. Zona Bran – Fundata – Rucăr colorată și texturată după altitudine și pantă, cu un shader propriu.
2. Coliziunea camerei cu terenul.
3. Castelul Bran simplificat (corpuri, turnuri, acoperișuri), pe poziția reală.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Drumul DN73 ca traseu pe teren
- Păduri instanțiate după pantă
- Zăpadă după altitudine
- Ceață în văi
- Hartă dinamică văzută de sus, cu poziția și orientarea camerei

### 14. Tancodrom

Un poligon cu tancuri care se deplasează pe teren accidentat și un elicopter care le survolează.

**Cerințe:**

1. Teren (procedural sau un decupaj SRTM).
2. Cel puțin 3 tancuri cu turelă și țeavă articulate (graf de scenă), care se înclină după teren.
3. Elicopter cu rotor animat.
4. Zi și noapte, cu nori.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Proiectile și explozii
- Praf și urme pe teren
- Proiectoare noaptea
- Cameră din tanc, cu HUD

### 15. Oraș în stil Barbie Land (inspirat)

Un oraș de jucărie în culori pastel, străbătut cu o mașină decapotabilă.

**Cerințe:**

1. Oraș stilizat în culori pastel: case, străzi, piscină, plajă, palmieri.
2. O mașină decapotabilă din piese, cu roți care se rotesc și roțile din față care virează.
3. Mașina este condusă de jucător (W/S, A/D), cu o cameră care o urmărește.
4. Cer senin, cu ciclu zi–noapte.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Toon shading cu contur
- Roată mare (de bâlci) animată
- Apus
- Instanțiere de clădiri
- Capotă care se ridică și se coboară
- Intersecții cu semafoare și mașini autonome pe trasee

### 16. Oraș antic: Atena, Roma sau Pompei

O cetate antică cu temple, for și amfiteatru, cu sute de coloane.

**Cerințe:**

1. Clădirile cetății: un templu cu colonade (Acropola), un for cu porticuri, un amfiteatru, case. Teren.
2. Toate coloanele desenate instanțiat (un buffer cu matricele lor, `glDrawElementsInstanced`).
3. Cer cu ciclu zi–noapte.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Comutare între reconstrucție și ruine
- Erupția Vezuviului, cu fum și ceață
- Ciclul zilei cu umbre lungi
- Torțe noaptea
- Tur cu camera pe un traseu

### 17. Karting la Prejmer

Curse de karting pe pista de lângă Prejmer, cu adversari și cronometru.

**Cerințe:**

1. Traseul pistei (`Spline` închis) și mesh-ul ei, după imaginea satelitară sau OpenStreetMap, așezate pe teren.
2. Kart-ul din piese, cu roți care se rotesc și roțile din față care virează.
3. Fizică simplificată: accelerare, frânare, viraj, frecare.
4. Cameră în kart (cu volan) și cameră din exterior.
5. Bord: viteză, tur, cronometru.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Adversari care urmăresc traseul
- Coliziune cu parapetele
- Urme de frânare
- Noapte cu proiectoare
- Reluarea turului

### 18. Globul Pământului

Pământul văzut din spațiu, cu granițe, capitale, relief și Luna.

**Cerințe:**

1. Sferă cu textura apelor și a continentelor, cu coordonate de textură din latitudine și longitudine.
2. Granițele țărilor.
3. Numele capitalelor ca etichete, doar pe fața vizibilă a globului.
4. Relief prin normal map.
5. Pământul se rotește în jurul axei înclinate, iar Luna orbitează.
6. Cer cu stele.

**Extensii** (cel puțin trei, câte una pentru fiecare membru):

- Luminile orașelor pe partea de noapte
- Atmosferă (Fresnel)
- Click pe o capitală
- Zoom cu LOD

### 19. Simulator de trafic

Să se dezvolte o aplicație care simulează traficul vehiculelor într-un circuit rutier. Vehiculele trebuie să navigheze autonom, să urmeze regulile de trafic, să reacționeze la alte vehicule, și să se miște eficient în circuit

Accentul se pune pe corectitudinea și realismul simulării

**Scena 3D:** Un cartier cu cel puțin 8 străzi și 4 intersecții, semafoare și vehicule încărcate din fișiere.

**Cerințe:**

1. **Rețeaua de drumuri**
    - Va exista o rețea prin care vehiculele vor naviga
    - Drumurile vor fi drepte sau curbate (minim 8 drumuri)
    - Vor exista intersecții (minim 4 intersecții)
    - Vor exista rute multiple de la punctul A la punctul B
2. **Vehiculele**
    - Vehiculele trebuie să fie autonome
    - Fiecare vehicul trebuie:
        - Să fie instanțiat în scenă
        - Să aleagă o destinație
        - Să navigheze în circuit spre destinația dorită
        - Să ajungă la destinație
    - Odată ajuns la destinație, fie dispare, fie primește o nouă destinație
3. **Planificarea rutelor**
    - Vehiculele trebuie să proceseze o rută
    - Se va folosi un algoritm pentru optimizarea rutei alese, din următoarele variante:
        - A*
        - Dijkstra
        - Breadth-First Search
        - grid de navigare (în locul NavMesh)
4. **Regulile de trafic**
    - Vehiculele trebuie să urmeze regulile fundamentale de trafic:
        - Păstrarea benzii
        - Oprirea la lumina roșie
        - Deplasarea la lumina verde
        - Evitarea coliziunii
        - Acordarea priorității de dreapta
5. **Intersecțiile**
    - Pot exista intersecții cu sau fără semafor
    - Toate semafoarele sunt automatizate
6. **Evitarea coliziunii**
    - Vehiculele:
        - Vin cu sistem de frânare
        - Nu trebuie să intre unul în altul
        - Vor păstra distanța regulamentară între ele
7. **Controlul simulării**
    - Vor exista unelte pentru a manipula simularea:
        - Buton de start
        - Buton de pauză
        - Buton de reset
        - Slider pentru viteza simulării
8. **Panoul de statistici**
    - Va exista un panou ce dispune de statistici pe parcursul rulării
    - Se va ține cont de
        - Numărul de vehicule
        - Media timpului petrecut într-o cursă
        - Timpul de așteptare în intersecții
        - Numărul de curse completate
        - Viteza medie a vehiculelor
9. **Performanța**
    - Pentru 20 de vehicule, simularea trebuie să ruleze la minim 60 FPS

### 20. Generator de planete

Să se dezvolte o aplicație care generează procedural planete explorabile

**Scena 3D:** Planeta generată în jurul unui soare, cu cer înstelat; la suprafață, cer cu nori și soare.

**Cerințe:**

1. **Generarea planetelor**
    - Aplicația trebuie să genereze planete din cod
    - O planetă este generată dintr-un seed
    - Un seed diferit înseamnă o planetă diferită
    - Generarea este deterministă; același seed = aceeași planetă
    - Va exista un buton pentru generarea unei planete noi
2. **Vizualizarea planetelor**
    - Planeta trebuie să fie un obiect sferic 3D, dar nu o sferă perfectă
    - Vor exista denivelări de teren, munți, văi, și zone plane
    - Topologia planetelor va fi optimizată
3. **Sistemul de biom**
    - Pe o planetă pot exista diferite biomuri
    - Proiectul va conține cel puțin următoarele:
        - Pădure
        - Câmpie
        - Ocean
        - Deșert
        - Junglă
        - Tundră
4. **Explorarea**
    - Planetele vor fi explorabile
    - Utilizatorul poate roti planeta pentru a o vizualiza
    - Utilizatorul poate ateriza și merge pe planetă
    - Mediile se vor încărca dinamic pentru a optimiza resursele
5. **Interfața utilizatorului**
    - Aplicația va conține un panou cu următoarele:
        - Buton de generare al planetelor
        - Seed-ul planetei selectate
        - Informații generale despre planetă
6. **Performanță**
    - Aplicația trebuie să păstreze minim 60 FPS pe parcursul rulării
    - Se vor folosi tehnici de optimizare precum
        - Management-ul de memorie
        - Pooling de obiecte
        - Nivel de detaliu determinat de distanță
    - Generarea unei planete are loc în maxim 10 secunde

### 21. Misiuni de drone

Să se dezvolte o aplicație în care utilizatorii pot programa misiuni pentru drone într-un mediu 3D, cu teren, obstacole, și alte obiecte zburătoare

**Scena 3D:** Teren cu dealuri, clădiri și copaci, cer cu nori; dronele și păsările sunt modele încărcate din fișiere.

**Cerințe:**

1. **Funcționalitatea dronelor**
    - Se începe de la un grup de cel puțin 15 drone ce zboară deasupra unui teren
    - Dronele își sincronizează zborul și păstrează distanță una față de cealaltă
    - Fiecare dronă are un video feed. Perspectiva lor va fi redată în panoul de control
2. **Desemnarea misiunilor**
    - Utilizatorul poate să programeze misiuni
    - Înainte de începerea misiunii, trebuie desenat pe teren traseul ce va fi parcurs de drone
    - Traseul desenat este vizibil pe teren, dar poate fi ascuns printr-un toggle
    - O misiune va fi completată după ce grupul de drone și-a terminat traseul
3. **Comportament în misiune**
    - Utilizatorul poate alege ce formație va lua grupul de drone în timpul zborului
    - Formațiunile pot lua forma de:
        - Linie
        - V
        - Cerc
        - Grid
    - Dronele se vor repoziționa treptat (nu instantaneu) pentru a lua noua formă
    - Dacă o dronă e doborâtă sau ștearsă din grup, celelalte drone se vor poziționa pentru a reconstrui forma selectată
4. **Obstacole terestre**
    - Pe teren vor exista obstacole (clădiri, copaci etc.)
    - Dronele vor încerca să le evite fără să intre în ele
    - La coliziune, drona va fi doborâtă
    - Vor exista și denivelări cum ar fi dealuri
    - Dronele vor avea o distanță minimă deasupra terenului, și vor știi să se ridice pentru a evita coliziunea cu un deal
5. **Obstacole aeriene**
    - În scenă vor exista și păsări pe care dronele încearcă să le evite
    - Coliziunea cu o pasăre va doborî drona
    - Va exista și vânt care bate dintr-o anumită direcție și afectează viteza dronelor
6. **Panoul de control**
    - Interfața vizuală trebuie să conțină:
        - Un buton pentru inițializarea unei misiuni noi
        - Un buton pentru începerea misiunii, după ce a fost desenat traseul
        - Butoane care permit selecția formațiunii luate de drone
        - Toggle pentru a ascunde/afișa traseul dronelor
        - Un bord care conține date despre fiecare dronă:
            - Status activ/inactiv
            - Viteza
            - Video feed

### 22. Depozit inteligent

Să se dezvolte o aplicație care simulează un depozit automat

Depozitul dispune de roboți care transportă produse printre rafturi, evitând coliziunea, și completând sarcinile optim

Aplicația permite utilizatorilor să configureze planul depozitului, să genereze comenzi, să monitorizeze activitatea roboților, și să analizeze performanța

**Scena 3D:** O hală închisă, cu lumini de tavan, rafturi, stații și roboți încărcați din fișiere.

**Cerințe:**

1. **Planul depozitului**
    - Va exista o scenă ce conține
        - Rafturi pentru depozitare (minim 50)
        - Stații de primire a produselor (minim 2)
        - Stații de expediere a produselor (minim 2)
        - Pasaje de transport
    - Depozitul este reprezentat ca un graf/grid navigabil
2. **Inventarul**
    - Aplicația va avea propriul inventar
    - Fiecare produs va avea
        - Id
        - Nume
        - Cantitate
        - Locația din depozit
    - Utilizatorul poate să
        - Adauge produse
        - Șteargă produse
        - Genereze comenzi de primire/livrare
3. **Roboți autonomi**
    - Roboții trebuie să opereze independent
    - Vor exista minim 5 roboți
    - Fiecare robot trebuie
        - Să primească sarcini de ridicare sau expediere de produse
        - Să navigheze printre rafturi la destinație
        - Pentru ridicare:
            - Să obțină produsul livrat
            - Să plaseze produsul pe raft
        - Pentru expediere
            - Să obțină produsul de pe raft
            - Să trimită produsul spre expediere
        - Să revină la final pentru alte sarcini
4. **Navigarea**
    - Roboții trebuie să navigheze prin depozit
    - Pentru navigare se va folosi unul din următorii algoritmi:
        - A*
        - Dijkstra
        - Breadth-First Search
        - grid de navigare (în locul NavMesh)
5. **Programarea sarcinilor**
    - Comenzile generează sarcini
    - Vor exista sarcini de:
        - Primire a produselor
        - Expediere a produselor
    - Sistemul alocă sarcini roboților
    - Posibile strategii de programare:
        - Cel mai apropiat robot
        - Primul robot valabil
        - Coadă de priorități
        - Cea mai scurtă estimare de completare a sarcinilor
6. **Evitarea coliziunii**
    - Roboții trebuie să evite coliziunea
    - Posibile variante:
        - Sistem de rezervare
        - Așteptare la intersecții
        - Replanificare dinamică
        - Evitare locală
        - Reguli de trafic
7. **Interfața utilizatorului**
    - Vor exista următoarele elemente pentru controlul simulării
        - Buton de start
        - Buton de pauză
        - Buton de resetare a simulării
        - Slider pentru viteza simulării
8. **Panoul de statistici**
    - Vor fi afișate statistici în timp real:
        - Roboții activi
        - Comenzile completate
        - Comenzile în așteptare
        - Timpul mediu de livrare
        - Distanța acoperită de fiecare robot
9. **Performanța**
    - Simulatorul trebuie să ruleze fără probleme de performanță pentru minim 10 roboți, 200 de produse în inventar, și generare continuă de comenzi

### 23. Recrearea luptelor istorice

Să se dezvolte o aplicație care simulează o luptă istorică

Utilizatorul poate seta parametrii ce afectează armatele, terenul, și condițiile de luptă. Armatele vor începe apoi bătălia, urmând tactici prestabilite și un AI de luptă

Simulatorul va avea plauzibilitate istorică, chiar dacă acuratețea nu este perfectă

Exemple:
- Bătălia de la Hastings (1066)
- Bătălia de la Rovine (1395)
- Bătălia de la Waterloo (1815)

**Scena 3D:** Câmpul de luptă pe relief, cu cer și nori; unitățile se desenează instanțiat.

**Cerințe:**

1. **Editor pentru câmpul de luptă**
    - Utilizatorul poate configura circumstanțele câmpului de luptă
        - Terenul
        - Poziția armatelor
        - Obiectivele
2. **Compoziția armatelor**
    - Utilizatorul poate configura tipurile de unități din cadrul armatelor:
        - Infanteria
        - Cavaleria
        - Arcașii (sau echivalentul unităților cu atac la distanță)
3. **AI-ul unităților**
    - Unitățile trebuie să aibă comportament autonom. De exemplu:
        - Să se deplaseze către inamic
        - Să atace când se află la distanță suficientă
        - Să se oprească când e blocat
4. **Parametrii de tactică**
    - Utilizatorul poate schimba condițiile de luptă înainte ca aceasta să înceapă
        - Mărimea armatelor
        - Formațiunea
        - Morala armatelor
        - Vremea
        - Plasarea inițială
        - Avantajele de teren
5. **Simularea luptelor**
    - Bătălia începe automat în momentul în care armatele se angajează în luptă:
    - Factori de luptă includ
        - Puterea de atac
        - Distanța de atac
        - Apărarea
        - Acuratețea
        - Modificatorii de teren
6. **Interfața utilizatorului**
    - Vor exista următoarele elemente pentru controlul simulării:
        - Buton de start
        - Buton de pauză
        - Buton pentru resetarea simulării
        - Slider pentru viteza simulării
7. **Panou de statistici**
    - Vor fi afișate statistici în timp real:
        - Soldați rămași din fiecare unitate (infanterie, cavalerie etc.)
        - Soldații răniți
        - Timpul scurs
        - Suprafața terenului controlat de fiecare armată
8. **Performanța**
    - Simularea trebuie să ruleze fără probleme de performanță pentru minim 100 de unități

### 24. Modul de dialog

Să se dezvolte un modul care permite utilizatorilor să creeze, editeze și afișeze dialog într-un program

Sistemul va dispune de redarea dialogului, opțiuni multiple de răspuns, ramuri de dialog, condiții, evenimente, și persistență

**Scena 3D:** Un sat sau un han cu personaje 3D; camera se apropie de personajul care vorbește.

**Cerințe:**

1. **Modelul de date**
    - Dialogul trebuie stocat independent de cod
    - Fișierul dialogului trebuie salvat în format binar
    - Fiecare nod de dialog trebuie să salveze
        - Textul asociat liniei de dialog
        - Următorul nod
        - Emițătorul (dacă există)
        - Lista alegerilor pentru progresia dialogului (dacă există)
    - Dacă nodul este narațiune, atunci nu va avea emițător
2. **Interfața utilizatorului**
    - Interfața trebuie să conțină
        - Numele emițătorului
        - Portretul (opțional, activat printr-un toggle)
        - Textul
        - Alegeri de răspuns
        - Buton de continuare
    - Proiectul va veni cu cel puțin un design implicit pentru cutia de dialog și alte componente grafice, realizate în Blender sau alt soft de design
3. **Dialog ramificat**
    - Jucătorul poate alege una din multiplele variante de răspuns
    - În funcție de răspuns, dialogul va continua pe o altă ramură
4. **Dialog condițional**
    - Variantele de dialog pot să depindă de o anumită condiție
    - De exemplu, o variantă poate fi valabilă doar dacă jucătorul:
        - Are un item
        - A completat o sarcină
        - A ales o anumită variantă la o conversație precedentă
5. **Evenimente de dialog**
    - Dialogul poate activa diferite evenimente
    - Exemple:
        - Începe/Termină o sarcină
        - Primește/Înmânează un item
        - Deschide magazinul
        - Crește nivelul de experiență al jucătorului
6. **Persistență**
    - Starea dialogului trebuie salvată
    - Exemple:
        - Conversația curentă
        - Variantele de răspuns alese
        - Conversațiile completate
7. **Editor vizual**
    - Programatorul poate vizualiza dialogurile sub formă de graf de noduri
    - Alegând un nod, programatorul poate edita dialogul asociat acestuia

### 25. Sistem meteo

Să se dezvolte un modul care permite tranziția dintre diferite condiții meteorologice

Sistemul va fi proiectat astfel încât să poată fi integrat în alte proiecte ce implementează vremea

**Scena 3D:** Un peisaj cu copaci, iarbă și o casă, sub cerul a cărui vreme o controlează modulul.

**Cerințe:**

1. **Condiții meteorologice**
    - Sistemul va conține următoarele condiții:
        - Cer senin
        - Cer înnorat
        - Ploaie
        - Ploaie torențială
        - Furtună
        - Ninsoare
        - Ceață
        - Vânt
    - Tranziția dintre diferite condiții se face treptat, nu instantaneu
2. **Efecte vizuale**
    - Sistemul va comunica vizual vremea curentă
    - Vor exista următoarele efecte:
        - Stropi de ploaie
        - Fulgi de zăpadă
        - Particule de ceață
        - Particule de nori
        - Fulgere
        - Suprafețe umede
3. **Lumina și mediul**
    - Vremea afectează mediul
    - Exemple:
        - Cerul senin vine cu lumină puternică
        - Ploaia vine cu lumină redusă
        - Furtuna vine cu lumină spontană cauzată de fulgere
4. **Audio**
    - Condițiile meteorologice sunt complementate de sunete corespunzătoare
    - Exemple: ploaie, vânt, tunet, ambianță de zăpadă
5. **Sistemul de vânt**
    - Vântul va afecta cel puțin unul din următoarele elemente din mediu: copacii, iarba, particulele, norii, sau alte obiecte
6. **Fulgerele**
    - Fulgerele sunt generate dinamic, nefolosind o animație predefinită
    - Momentul generării este aleatoriu
7. **Panoul de control**
    - Aplicația va conține un panou ce permite testarea condițiilor meteorologice
    - Panoul va conține:
        - Buton de pauză al simulării
        - Buton de reset al simulării
        - Slider pentru intensitatea vremii curente
        - Slider pentru tranziția de la o vreme la alta
8. **Ciclu automat**
    - Sistemul poate genera propria prognoză pe parcursul unei zile, fără intervenția utilizatorului
    - Prognoză nu trebuie să fie complet realistă, dar se dorește plauzibilitate
9. **Performanță**
    - Sistemul trebuie să păstreze minim 60 FPS indiferent de intensitatea condiției meteo active

### 26. Hartă dinamică

Să se dezvolte o hartă dinamică, ce permite vizualizarea scenei curente de sus printr-o interfață 2D

**Scena 3D:** Un oraș sau o pădure explorată la persoana a treia, cu personaje (NPC) și obiective.

**Cerințe:**

1. **Randare**
    - Harta trebuie să conțină o reprezentare a scenei active
    - Randarea se actualizează odată cu deplasarea jucătorului
2. **Urmărirea jucătorului**
    - Simbolul jucătorului va fi poziționat corect pe hartă, relativ la poziția sa pe scenă
    - Se va folosi un simbol din care reiese și orientarea jucătorului, de exemplu un triunghi
    - Harta va urmări implicit jucătorul
    - Ținta urmărită poate fi configurabilă (player, NPC etc.)
3. **Moduri de orientare**
    - Modulul va dispune de 2 moduri:
        - Orientare după jucător: simbolul jucătorului va fi mereu orientat în sus, iar harta se va roti în jurul acestuia
        - Orientare spre nord: harta rămâne fixată, iar simbolul jucătorului se rotește în funcție de orientarea acestuia
4. **Zoom**
    - Utilizatorul poate face zoom pe hartă:
        - Printr-un slider
        - Prin rotița mouse-ului
    - Vor fi stabilite limite minime/maxime de zoom
5. **Iconițe**
    - Modulul permite configurarea iconițelor pentru obiectele de pe hartă
    - Vor exista iconițe pentru:
        - Jucător
        - Alte personaje
        - Sarcini/obiective
        - Locații
6. **Iconițe dinamice**
    - Iconițele apar și dispar pe parcursul jocului
    - Exemple:
        - Când o sarcină începe sau se termină, iconița acesteia va fi actualizată pe hartă
        - Când jucătorul intră într-o locație nouă, iconițele personajelor relevante apar pe hartă
7. **Filtru bazat pe distanță**
    - Framework-ul va randa iconițele aflate doar la o anumită distanță
    - Raza randării va fi configurabilă
8. **Sistem de direcție**
    - Sistemul permite navigarea spre un obiectiv
    - Jucătorul poate selecta un obiectiv. Harta va indica distanța până acolo și direcția spre acel obiectiv
9. **Limitele hărții**
    - Framework-ul ține cont de obiectele aflate la marginea hărții vizibile
    - Când o iconiță iese din raza vizibilității, aceasta ar trebui să dispară treptat, nu instantaneu
10. **Fog of war**
    - Modulul poate ascunde zonele neexplorate de jucător
    - O dată ce jucătorul acoperă terenul respectiv, zona devine treptat vizibilă pe hartă
11. **Interfața utilizatorului**
    - Interfața vizuală trebuie să conțină cel puțin următoarele:
        - Slider pentru zoom
        - Toggle pentru a afișa/ascunde harta
        - Toggle pentru afișarea hărții în format mini sau pe tot ecranul
        - Toggle pentru a schimba modul de orientare
    - Vor exista și scurtături configurabile pentru controalele menționate

