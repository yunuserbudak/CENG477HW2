// JSON scene reader and PPM writer for CENG477 HW2.
// Fills ImageGenerator: CameraList, objects, backgroundColor, cullingEnabled.

#include "imageGenerator.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <unordered_map>

// ---------------------------------------------------------------------------
// Minimal JSON parser (objects, arrays, strings, numbers, true/false/null).
// Layout-independent: whitespace and key order do not matter.
// ---------------------------------------------------------------------------
namespace {

struct JsonValue {
    enum Kind { NUL, BOOL, NUMBER, STRING, ARRAY, OBJECT } kind = NUL;
    bool b = false;
    double num = 0;
    std::string str;
    std::vector<JsonValue> arr;
    std::map<std::string, JsonValue> obj;

    const JsonValue &at(const std::string &key) const {
        if (kind != OBJECT) throw std::runtime_error("expected an object when looking up \"" + key + "\"");
        auto it = obj.find(key);
        if (it == obj.end()) throw std::runtime_error("missing key \"" + key + "\"");
        return it->second;
    }
    double asNumber() const {
        if (kind != NUMBER) throw std::runtime_error("expected a number");
        return num;
    }
    int asInt() const { return (int)asNumber(); }
    bool asBool() const {
        if (kind != BOOL) throw std::runtime_error("expected true/false");
        return b;
    }
    const std::string &asString() const {
        if (kind != STRING) throw std::runtime_error("expected a string");
        return str;
    }
    const std::vector<JsonValue> &asArray() const {
        if (kind != ARRAY) throw std::runtime_error("expected an array");
        return arr;
    }
};

class JsonParser {
public:
    explicit JsonParser(const std::string &text) : s(text), p(0) {}

    JsonValue parseDocument() {
        JsonValue v;
        parseValue(v);
        skipWs();
        if (p != s.size()) fail("unexpected characters after the end of the document");
        return v;
    }

private:
    const std::string &s;
    size_t p;

    [[noreturn]] void fail(const std::string &msg) {
        size_t line = 1;
        for (size_t i = 0; i < p && i < s.size(); ++i) if (s[i] == '\n') ++line;
        throw std::runtime_error("JSON error at line " + std::to_string(line) + ": " + msg);
    }

    void skipWs() {
        while (p < s.size() && (s[p] == ' ' || s[p] == '\n' || s[p] == '\r' || s[p] == '\t')) ++p;
    }

    void expect(char c) {
        skipWs();
        if (p >= s.size() || s[p] != c) fail(std::string("expected '") + c + "'");
        ++p;
    }

    void parseValue(JsonValue &v) {
        skipWs();
        if (p >= s.size()) fail("unexpected end of file");
        char c = s[p];
        if (c == '{') parseObject(v);
        else if (c == '[') parseArray(v);
        else if (c == '"') { v.kind = JsonValue::STRING; parseString(v.str); }
        else if (c == 't' && s.compare(p, 4, "true") == 0)  { v.kind = JsonValue::BOOL; v.b = true;  p += 4; }
        else if (c == 'f' && s.compare(p, 5, "false") == 0) { v.kind = JsonValue::BOOL; v.b = false; p += 5; }
        else if (c == 'n' && s.compare(p, 4, "null") == 0)  { v.kind = JsonValue::NUL; p += 4; }
        else if (c == '-' || c == '+' || c == '.' || (c >= '0' && c <= '9')) parseNumber(v);
        else fail(std::string("unexpected character '") + c + "'");
    }

    void parseNumber(JsonValue &v) {
        const char *start = s.c_str() + p;
        char *end = nullptr;
        double d = std::strtod(start, &end);
        if (end == start) fail("bad number");
        p += (size_t)(end - start);
        v.kind = JsonValue::NUMBER;
        v.num = d;
    }

    void parseString(std::string &out) {
        expect('"');
        out.clear();
        while (true) {
            if (p >= s.size()) fail("unterminated string");
            char c = s[p++];
            if (c == '"') break;
            if (c == '\\') {
                if (p >= s.size()) fail("unterminated escape");
                char e = s[p++];
                switch (e) {
                    case '"': out += '"'; break;
                    case '\\': out += '\\'; break;
                    case '/': out += '/'; break;
                    case 'b': out += '\b'; break;
                    case 'f': out += '\f'; break;
                    case 'n': out += '\n'; break;
                    case 'r': out += '\r'; break;
                    case 't': out += '\t'; break;
                    case 'u': // keep ASCII range only; file names are plain
                        if (p + 4 > s.size()) fail("bad \\u escape");
                        out += (char)std::strtol(s.substr(p, 4).c_str(), nullptr, 16);
                        p += 4;
                        break;
                    default: fail("bad escape");
                }
            } else {
                out += c;
            }
        }
    }

    void parseArray(JsonValue &v) {
        v.kind = JsonValue::ARRAY;
        expect('[');
        skipWs();
        if (p < s.size() && s[p] == ']') { ++p; return; }
        while (true) {
            v.arr.emplace_back();
            parseValue(v.arr.back());
            skipWs();
            if (p < s.size() && s[p] == ',') { ++p; continue; }
            expect(']');
            return;
        }
    }

    void parseObject(JsonValue &v) {
        v.kind = JsonValue::OBJECT;
        expect('{');
        skipWs();
        if (p < s.size() && s[p] == '}') { ++p; return; }
        while (true) {
            skipWs();
            std::string key;
            parseString(key);
            expect(':');
            parseValue(v.obj[key]);
            skipWs();
            if (p < s.size() && s[p] == ',') { ++p; continue; }
            expect('}');
            return;
        }
    }
};

Point3D toPoint(const JsonValue &v) {
    const auto &a = v.asArray();
    if (a.size() != 3) throw std::runtime_error("expected an array of 3 numbers");
    return Point3D(a[0].asNumber(), a[1].asNumber(), a[2].asNumber());
}

} // namespace

// ---------------------------------------------------------------------------
// Scene loading: fills CameraList, objects, backgroundColor, cullingEnabled.
// One Object is made per instance (its mesh's vertices are copied in, and
// triangles are re-indexed to 0-based indices into that object's vertices).
// ---------------------------------------------------------------------------
bool ImageGenerator::loadScene(const std::string &fileName) {
    std::ifstream in(fileName, std::ios::binary);
    if (!in) {
        std::cerr << "Cannot open input file: " << fileName << "\n";
        return false;
    }
    std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    try {
        JsonValue root = JsonParser(text).parseDocument();

        backgroundColor = toPoint(root.at("backgroundColor"));
        cullingEnabled = root.at("culling_enabled").asBool();

        CameraList.clear();
        for (const auto &c : root.at("cameras").asArray()) {
            const std::string &type = c.at("type").asString();
            CameraType ct;
            if (type == "perspective") ct = perspective;
            else if (type == "orthographic") ct = orthographic;
            else throw std::runtime_error("unknown camera type \"" + type + "\"");
            const JsonValue &ip = c.at("imagePlane");
            Camera cam(ct, toPoint(c.at("position")), toPoint(c.at("gaze")), toPoint(c.at("up")),
                       ip.at("left").asNumber(), ip.at("right").asNumber(),
                       ip.at("bottom").asNumber(), ip.at("top").asNumber(),
                       ip.at("near").asNumber(), ip.at("far").asNumber(),
                       ip.at("horRes").asInt(), ip.at("verRes").asInt());
            cam.outputName = c.at("outputName").asString();
            CameraList.push_back(cam);
        }

        // vertex positions and colors, index = id - 1
        const auto &verts = root.at("vertices").asArray();
        std::vector<Point3D> positions, colors;
        positions.reserve(verts.size());
        colors.reserve(verts.size());
        for (const auto &v : verts) {
            positions.push_back(toPoint(v.at("position")));
            colors.push_back(toPoint(v.at("color")));
        }

        // transformations, index = id - 1
        std::vector<Transformation> translations, scalings, rotations;
        for (const auto &t : root.at("translations").asArray()) {
            Point3D p = toPoint(t.at("value"));
            translations.push_back({translation, p.x, p.y, p.z, 0.0});
        }
        for (const auto &t : root.at("scalings").asArray()) {
            Point3D p = toPoint(t.at("value"));
            scalings.push_back({scaling, p.x, p.y, p.z, 0.0});
        }
        for (const auto &t : root.at("rotations").asArray()) {
            Point3D p = toPoint(t.at("axis"));
            rotations.push_back({rotation, p.x, p.y, p.z, t.at("angle").asNumber()});
        }

        // meshes: triangles as 1-based vertex ids, index = id - 1
        std::vector<std::vector<std::array<int,3>>> meshes;
        for (const auto &m : root.at("meshes").asArray()) {
            std::vector<std::array<int,3>> tris;
            const auto &list = m.at("triangles").asArray();
            tris.reserve(list.size());
            for (const auto &t : list) {
                const auto &a = t.asArray();
                if (a.size() != 3) throw std::runtime_error("a triangle must have 3 vertex ids");
                std::array<int,3> tri;
                for (int k = 0; k < 3; ++k) {
                    tri[k] = a[k].asInt();
                    if (tri[k] < 1 || tri[k] > (int)positions.size())
                        throw std::runtime_error("triangle uses unknown vertex id " + std::to_string(tri[k]));
                }
                tris.push_back(tri);
            }
            meshes.push_back(tris);
        }

        objects.clear();
        for (const auto &i : root.at("instances").asArray()) {
            int meshId = i.at("meshId").asInt();
            if (meshId < 1 || meshId > (int)meshes.size())
                throw std::runtime_error("instance uses unknown mesh id " + std::to_string(meshId));

            Object obj;
            const std::string &type = i.at("type").asString();
            if (type == "solid") obj.solid = true;
            else if (type == "wireframe") obj.solid = false;
            else throw std::runtime_error("unknown instance type \"" + type + "\"");

            const auto &tris = meshes[meshId - 1];
            std::unordered_map<int, int> local;   // vertex id -> index in obj.vertices
            local.reserve(tris.size() * 3);
            obj.triangles.reserve(tris.size());
            for (const auto &t : tris) {
                std::array<int,3> tri;
                for (int k = 0; k < 3; ++k) {
                    auto it = local.find(t[k]);
                    if (it == local.end()) {
                        const Point3D &p = positions[t[k] - 1];
                        const Point3D &c = colors[t[k] - 1];
                        obj.vertices.push_back(Vertex(p.x, p.y, p.z, 1.0, c.x, c.y, c.z));
                        it = local.emplace(t[k], (int)obj.vertices.size() - 1).first;
                    }
                    tri[k] = it->second;
                }
                obj.triangles.push_back(tri);
            }

            for (const auto &t : i.at("transformations").asArray()) {
                const std::string &tt = t.at("type").asString();
                int id = t.at("id").asInt();
                const std::vector<Transformation> *list;
                if (tt == "translation") list = &translations;
                else if (tt == "scaling") list = &scalings;
                else if (tt == "rotation") list = &rotations;
                else throw std::runtime_error("unknown transformation type \"" + tt + "\"");
                if (id < 1 || id > (int)list->size())
                    throw std::runtime_error("unknown " + tt + " id " + std::to_string(id));
                obj.transformations.push_back((*list)[id - 1]);
            }

            objects.push_back(obj);
        }
    } catch (const std::exception &e) {
        std::cerr << fileName << ": " << e.what() << "\n";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// PPM output: writes camera1.Image (Image[y][x], y = 0 is the bottom row)
// to camera1.outputName. Channels are clamped to [0,255] and truncated.
// ---------------------------------------------------------------------------
static int toByte(double v) {
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (int)v;
}

bool ImageGenerator::writePPM(const Camera &camera1) {
    FILE *f = std::fopen(camera1.outputName.c_str(), "w");
    if (!f) {
        std::cerr << "Cannot open output file: " << camera1.outputName << "\n";
        return false;
    }
    std::fprintf(f, "P3\n# %s\n%d %d\n255\n", camera1.outputName.c_str(), camera1.horRes, camera1.verRes);
    for (int y = camera1.verRes - 1; y >= 0; --y) {      // top row first
        for (int x = 0; x < camera1.horRes; ++x) {
            const Point3D &c = camera1.Image[y][x];
            std::fprintf(f, "%d %d %d", toByte(c.x), toByte(c.y), toByte(c.z));
            std::fputc(x + 1 < camera1.horRes ? ' ' : '\n', f);
        }
    }
    std::fclose(f);
    return true;
}