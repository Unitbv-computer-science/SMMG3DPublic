# Date geografice pentru proiecte

Toate fișierele de aici sunt libere (domeniu public sau licență deschisă) și pot fi folosite în proiecte.
Se încarcă cu funcțiile din `engine/include/smmg/geo/`.

## Relief (SRTM, 1" ≈ 30 m, NASA/USGS, domeniu public)

| Fișier | Zona | Limite (lat N, lon E) | Rezoluție | Esantioane |
| --- | --- | --- | --- | --- |
| `brasov.r16` | Țara Bârsei: Brașov, Tâmpa, Postăvaru, Bran, Fundata, Prejmer, aeroportul Ghimbav, Predeal | 45.40–45.80, 25.20–25.85 | 2" (≈ 60 m) | 1172 × 721 |
| `tampa_postavaru.r16` | Brașov, Tâmpa, Poiana Brașov, Postăvaru | 45.54–45.68, 25.50–25.66 | 1" (≈ 30 m) | 578 × 506 |
| `bran_fundata.r16` | Bran, Moieciu, Fundata, Pasul Giuvala | 45.40–45.56, 25.22–25.42 | 1" | 723 × 579 |
| `bucuresti.r16` | București (centru și est) și Otopeni | 44.35–44.62, 26.00–26.25 | 2" | 451 × 487 |

Fiecare `.r16` are alături un `.txt` cu dimensiunile și limitele. Exemplu:

```cpp
smmg::geo::SrtmTile tile = smmg::geo::LoadSrtm(smmg::paths::Resource("geo/tampa_postavaru.r16"));
smmg::geo::HeightField terrain = smmg::geo::ToHeightField(tile);    // metri, centrat în origine
glm::vec2 tampa = smmg::geo::GeoToLocal(45.6365, 25.5956, tile.bounds); // (x, z) al vârfului Tâmpa
```

Pentru alte zone: descărcați placa de 1 × 1 grade (de exemplu
`https://s3.amazonaws.com/elevation-tiles-prod/skadi/N45/N45E025.hgt.gz`, apoi dezarhivați) și decupați-o cu
`tools/srtm_crop.py`, sau încărcați direct fișierul `.hgt` cu `LoadSrtm`.

## Imagini satelitare (Copernicus Sentinel-2, 10 m/pixel)

`brasov_sat.jpg`, `tampa_postavaru_sat.jpg`, `bran_fundata_sat.jpg` acoperă exact limitele decupajelor SRTM cu
același nume, cu nordul sus. Se încarcă cu `TextureOptions{.flipVertically = false}` și se aplică pe
`smmg::geometry::Terrain` (coordonatele de textură (0, 0) = colțul nord-vest).

Sursa: *conține date Copernicus Sentinel modificate (2024)*, produsul S2A_35TLL_20240731 (TCI), prelucrat cu
`tools/sentinel_drape.py`. Licența Copernicus permite folosirea liberă cu mențiunea sursei. Pe marginea de est a
decupajului `brasov` (după 25.83° E) imaginea se termină și ultimii pixeli sunt repetați.

## Globul Pământului

| Fișier | Conținut |
| --- | --- |
| `earth_color.jpg` | culori după altitudine și adâncime, cu umbrire de relief (2048 × 1024, echirectangular) |
| `earth_normal.png` | harta de normale în spațiul tangent (x spre est, y spre nord) |
| `earth_height.png` | elevația: 128 = nivelul mării, o treaptă = 40 m |
| `capitals.geojson` | 199 de capitale (Natural Earth, domeniu public) |
| `borders.geojson` | granițele terestre (Natural Earth 1:50m) |
| `countries.geojson` | contururile țărilor, cu nume (Natural Earth 1:110m) |

Texturile sunt generate cu `tools/make_globe_textures.py` din dalele de elevație „terrarium”
(Mapzen/AWS Terrain Tiles, derivate din SRTM, GMTED2010 și ETOPO1, domeniu public).

## Căi ferate

`railways_ro.geojson`: căile ferate din zona României (Natural Earth 1:10m, domeniu public), de exemplu
pentru traseul București – Ploiești – Predeal – Brașov. Precizia este de ordinul sutelor de metri.

`rail_predeal_brasov.geojson`: tronsonul Predeal – Brașov (≈ 27 km) extras din fișierul de mai sus, ca o singură
linie, plus patru stații (Predeal, Timișu de Jos, Dârste, Brașov) ca puncte. Coordonatele stațiilor sunt
aproximative.

## Ce nu există aici

OpenStreetMap (clădiri, străzi, contururile pistelor) nu este inclus. Echipele care au nevoie de contururi exacte
le exportă singure de pe openstreetmap.org (Export → zona dorită → `.osm`, apoi convertit în GeoJSON, de exemplu
cu https://geojson.io) și menționează licența ODbL în `CREDITS.md`.
