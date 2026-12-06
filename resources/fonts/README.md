# Fonturi

| Fișier | Conținut | Sursă și licență |
| --- | --- | --- |
| `DejaVuSerif-ro.ttf` | DejaVu Serif, redus la literele latine (cu ă, â, î, ș, ț) | [DejaVu Fonts](https://dejavu-fonts.github.io/), licența Bitstream Vera (modificările DejaVu sunt în domeniul public); redus cu `tools/make_villagers.py` |

Fontul implicit al ImGui nu are diacritice. Pentru texte în română, adăugați fontul înainte de primul cadru
(de exemplu în `OnInit`), cu literele de care aveți nevoie:

```cpp
static const ImWchar ranges[] = {0x0020, 0x017F, 0x0218, 0x021B, 0x2013, 0x2026, 0};
ImGuiIO& io = ImGui::GetIO();
io.FontDefault = io.Fonts->AddFontFromFileTTF(smmg::paths::Resource("fonts/DejaVuSerif-ro.ttf").c_str(), 17.0f, nullptr, ranges);
```

Licența Bitstream Vera permite folosirea, copierea și redistribuirea fontului, inclusiv modificat, cu condiția ca
versiunea modificată să nu poarte numele „Bitstream” sau „Vera”.
