#include "smmg/geo/GeoJson.h"

#include "smmg/core/Log.h"
#include "smmg/core/Paths.h"

#include <cctype>
#include <charconv>
#include <cstdlib>
#include <stdexcept>

namespace smmg::geo {

namespace {

// Un parser JSON minimal, suficient pentru GeoJSON.
struct Json {
    enum class Kind { Null, Bool, Number, String, Array, Object };
    Kind kind = Kind::Null;
    double number = 0.0;
    bool boolean = false;
    std::string text;
    std::vector<Json> items;                         // Array
    std::vector<std::pair<std::string, Json>> members; // Object

    const Json* Find(const std::string& key) const
    {
        for (const auto& [k, v] : members) {
            if (k == key) {
                return &v;
            }
        }
        return nullptr;
    }
};

class Parser {
public:
    explicit Parser(const std::string& s) : src(s) {}

    Json Parse()
    {
        Json v = Value();
        Skip();
        return v;
    }

private:
    void Skip()
    {
        while (pos < src.size() && std::isspace(static_cast<unsigned char>(src[pos]))) {
            ++pos;
        }
    }

    char Peek()
    {
        Skip();
        if (pos >= src.size()) {
            throw std::runtime_error("sfarsit neasteptat");
        }
        return src[pos];
    }

    void Expect(char c)
    {
        if (Peek() != c) {
            throw std::runtime_error(std::string("astept '") + c + "'");
        }
        ++pos;
    }

    Json Value()
    {
        const char c = Peek();
        if (c == '{') {
            return Object();
        }
        if (c == '[') {
            return Array();
        }
        if (c == '"') {
            Json v;
            v.kind = Json::Kind::String;
            v.text = String();
            return v;
        }
        if (src.compare(pos, 4, "true") == 0 || src.compare(pos, 5, "false") == 0) {
            Json v;
            v.kind = Json::Kind::Bool;
            v.boolean = src[pos] == 't';
            pos += v.boolean ? 4 : 5;
            return v;
        }
        if (src.compare(pos, 4, "null") == 0) {
            pos += 4;
            return {};
        }
        Json v;
        v.kind = Json::Kind::Number;
        char* end = nullptr;
        v.number = std::strtod(src.c_str() + pos, &end);
        if (end == src.c_str() + pos) {
            throw std::runtime_error("valoare invalida");
        }
        v.text = src.substr(pos, end - (src.c_str() + pos));
        pos = end - src.c_str();
        return v;
    }

    std::string String()
    {
        Expect('"');
        std::string out;
        while (pos < src.size() && src[pos] != '"') {
            char c = src[pos++];
            if (c == '\\' && pos < src.size()) {
                const char e = src[pos++];
                switch (e) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u': {
                    unsigned code = 0;
                    std::from_chars(src.data() + pos, src.data() + pos + 4, code, 16);
                    pos += 4;
                    if (code >= 0xD800 && code <= 0xDBFF && src.compare(pos, 2, "\\u") == 0) { // pereche surogat
                        unsigned low = 0;
                        std::from_chars(src.data() + pos + 2, src.data() + pos + 6, low, 16);
                        pos += 6;
                        code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
                    }
                    // UTF-8
                    if (code < 0x80) {
                        out += static_cast<char>(code);
                    } else if (code < 0x800) {
                        out += static_cast<char>(0xC0 | (code >> 6));
                        out += static_cast<char>(0x80 | (code & 0x3F));
                    } else if (code < 0x10000) {
                        out += static_cast<char>(0xE0 | (code >> 12));
                        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                        out += static_cast<char>(0x80 | (code & 0x3F));
                    } else {
                        out += static_cast<char>(0xF0 | (code >> 18));
                        out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
                        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                        out += static_cast<char>(0x80 | (code & 0x3F));
                    }
                    break;
                }
                default: out += e; break;
                }
            } else {
                out += c;
            }
        }
        ++pos; // ghilimeaua de final
        return out;
    }

    Json Array()
    {
        Expect('[');
        Json v;
        v.kind = Json::Kind::Array;
        if (Peek() == ']') {
            ++pos;
            return v;
        }
        while (true) {
            v.items.push_back(Value());
            if (Peek() == ',') {
                ++pos;
                continue;
            }
            Expect(']');
            return v;
        }
    }

    Json Object()
    {
        Expect('{');
        Json v;
        v.kind = Json::Kind::Object;
        if (Peek() == '}') {
            ++pos;
            return v;
        }
        while (true) {
            Peek();
            std::string key = String();
            Expect(':');
            v.members.emplace_back(std::move(key), Value());
            if (Peek() == ',') {
                ++pos;
                continue;
            }
            Expect('}');
            return v;
        }
    }

    const std::string& src;
    std::size_t pos = 0;
};

glm::dvec2 ToPoint(const Json& j)
{
    if (j.items.size() < 2) {
        return {};
    }
    return {j.items[0].number, j.items[1].number};
}

std::vector<glm::dvec2> ToLine(const Json& j)
{
    std::vector<glm::dvec2> out;
    out.reserve(j.items.size());
    for (const Json& p : j.items) {
        out.push_back(ToPoint(p));
    }
    return out;
}

void AddPolygon(GeoFeature& f, const Json& rings)
{
    f.polygonStart.push_back(static_cast<int>(f.parts.size()));
    for (const Json& ring : rings.items) {
        f.parts.push_back(ToLine(ring));
    }
}

bool ReadGeometry(const Json& g, GeoFeature& f)
{
    const Json* type = g.Find("type");
    const Json* coords = g.Find("coordinates");
    if (!type || !coords) {
        return false;
    }
    const std::string& t = type->text;
    if (t == "Point") {
        f.type = GeoFeature::Type::Point;
        f.parts.push_back({ToPoint(*coords)});
    } else if (t == "MultiPoint") {
        f.type = GeoFeature::Type::Point;
        for (const Json& p : coords->items) {
            f.parts.push_back({ToPoint(p)});
        }
    } else if (t == "LineString") {
        f.type = GeoFeature::Type::Line;
        f.parts.push_back(ToLine(*coords));
    } else if (t == "MultiLineString") {
        f.type = GeoFeature::Type::Line;
        for (const Json& l : coords->items) {
            f.parts.push_back(ToLine(l));
        }
    } else if (t == "Polygon") {
        f.type = GeoFeature::Type::Polygon;
        AddPolygon(f, *coords);
    } else if (t == "MultiPolygon") {
        f.type = GeoFeature::Type::Polygon;
        for (const Json& poly : coords->items) {
            AddPolygon(f, poly);
        }
    } else {
        return false;
    }
    return true;
}

} // namespace

std::string GeoFeature::Property(const std::string& key, const std::string& fallback) const
{
    const auto it = properties.find(key);
    return it == properties.end() ? fallback : it->second;
}

double GeoFeature::NumberProperty(const std::string& key, double fallback) const
{
    const auto it = properties.find(key);
    if (it == properties.end() || it->second.empty()) {
        return fallback;
    }
    char* end = nullptr;
    const double v = std::strtod(it->second.c_str(), &end);
    return end == it->second.c_str() ? fallback : v;
}

std::vector<GeoFeature> LoadGeoJson(const std::string& path)
{
    std::vector<GeoFeature> features;
    std::string text;
    try {
        text = paths::ReadTextFile(path);
    } catch (const std::exception&) {
    }
    if (text.empty()) {
        log::Error("GeoJSON: nu pot citi {}", path);
        return features;
    }
    Json root;
    try {
        root = Parser(text).Parse();
    } catch (const std::exception& e) {
        log::Error("GeoJSON: {} este invalid ({})", path, e.what());
        return features;
    }
    const Json* list = root.Find("features");
    if (!list) {
        log::Error("GeoJSON: {} nu este un FeatureCollection", path);
        return features;
    }
    for (const Json& item : list->items) {
        const Json* geometry = item.Find("geometry");
        if (!geometry || geometry->kind != Json::Kind::Object) {
            continue;
        }
        GeoFeature f;
        if (!ReadGeometry(*geometry, f)) {
            continue;
        }
        if (const Json* props = item.Find("properties")) {
            for (const auto& [k, v] : props->members) {
                switch (v.kind) {
                case Json::Kind::String:
                case Json::Kind::Number: f.properties[k] = v.text; break;
                case Json::Kind::Bool: f.properties[k] = v.boolean ? "true" : "false"; break;
                default: break;
                }
            }
        }
        features.push_back(std::move(f));
    }
    log::Info("GeoJSON: {} ({} obiecte)", path, features.size());
    return features;
}

} // namespace smmg::geo
