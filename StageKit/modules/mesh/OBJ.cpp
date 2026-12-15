#include "Mesh.h"
#include <charconv>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>

namespace StageKit::Meshes {
Data loadOBJ(const string &path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open OBJ: " + path);
    vector<V> positions, normals, uv;
    // OBJ indexes each attribute separately, including both sides of a UV seam.
    using Corner = std::array<int, 3>;
    std::map<Corner, uint32_t> indexed;
    Data data;
    int line = 0;
    auto error = [&](const string &msg) {
        return std::runtime_error(path + ":" + std::to_string(line) + ": " + msg);
    };
    auto index = [&](const string &field, int count) {
        int n;
        auto end = field.data() + field.size();
        auto result = std::from_chars(field.data(), end, n);
        if (result.ec != std::errc() || result.ptr != end || n == 0 || n < -count || n > count)
            throw error("invalid OBJ index '" + field + "'");
        return n < 0 ? count + n : n - 1;
    };
    string raw;
    while (std::getline(file, raw)) {
        ++line;
        std::istringstream in(raw.substr(0, raw.find('#')));
        string op;
        if (!(in >> op)) continue;
        if (op == "v" || op == "vn" || op == "vt") {
            V v;
            if (!(in >> v.x >> v.y) || (op != "vt" && !(in >> v.z)) || !std::isfinite(dot(v, v)))
                throw error("invalid " + op);
            if (op == "vn" && len(v) < 1.e-8f) throw error("zero normal");
            if (op == "vn") normals.push_back(norm(v));
            else (op == "v" ? positions : uv).push_back(v);
        } else if (op == "f") {
            vector<Corner> face;
            for (string word; in >> word;) {
                size_t a = word.find('/'), b = a == string::npos ? a : word.find('/', a + 1);
                Corner key{index(word.substr(0, a), int(positions.size())), -1, -1};
                if (a != string::npos && a + 1 != b)
                    key[1] = index(word.substr(a + 1, b - a - 1), int(uv.size()));
                if (b != string::npos) key[2] = index(word.substr(b + 1), int(normals.size()));
                face.push_back(key);
            }
            if (face.size() < 3) throw error("face needs at least three corners");
            // Triangle fan for convex polygons. Use flat shading if vn is absent.
            for (size_t i = 2; i < face.size(); ++i) {
                auto pos = [&](size_t j) { return positions[face[j][0]]; };
                V n = cross(pos(i - 1) - pos(0), pos(i) - pos(0));
                if (len(n) < 1.e-12f) throw error("degenerate face");
                for (auto key : {face[0], face[i - 1], face[i]}) {
                    uint32_t id = uint32_t(data.vertices.size());
                    if (key[2] >= 0) id = indexed.emplace(key, id).first->second;
                    if (id == data.vertices.size()) {
                        V normal = key[2] < 0 ? norm(n) : normals[key[2]];
                        V st = key[1] < 0 ? V{} : uv[key[1]];
                        data.vertices.push_back({positions[key[0]], normal, st.x, st.y});
                    }
                    data.indices.push_back(id);
                }
            }
        }
    }
    if (file.bad()) throw error("error reading file");
    if (data.indices.empty()) throw error("no faces");
    return data;
}
} // namespace StageKit::Meshes
