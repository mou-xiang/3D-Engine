#include "model_manager.h"
#include "json_parser.h"
#include <fstream>
#include <sstream>
#include <iostream>

static std::string ReadFile(const char* path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error(std::string("Cannot open file: ") + path);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void ModelManager::LoadFromJson(const char* path) {
    std::string src = ReadFile(path);
    JsonValue root = ParseJson(src);

    const JsonValue& models = root["models"];
    for (size_t i = 0; i < models.size(); ++i) {
        const JsonValue& m = models[i];
        ModelEntry entry = {};

        std::string modelPath = m["path"].asString();
        entry.model = LoadModel(modelPath.c_str());
        if (entry.model.meshCount == 0) {
            std::cerr << "Warning: failed to load model: " << modelPath << "\n";
            continue;
        }

        const JsonValue& pos = m["position"];
        entry.position = {
            static_cast<float>(pos["x"].asDouble()),
            static_cast<float>(pos["y"].asDouble()),
            static_cast<float>(pos["z"].asDouble())
        };

        entry.scale = static_cast<float>(m["scale"].asDouble());

        const JsonValue& col = m["color"];
        entry.color = {
            static_cast<unsigned char>(col["r"].asDouble()),
            static_cast<unsigned char>(col["g"].asDouble()),
            static_cast<unsigned char>(col["b"].asDouble()),
            255
        };

        entries.push_back(entry);
        std::cout << "Loaded model: " << modelPath << "\n";
    }
}

void ModelManager::DrawAll() {
    for (const auto& e : entries) {
        DrawModel(e.model, e.position, e.scale, e.color);

        // Wireframe: brighter version of the solid color
        Color wc = {
            static_cast<unsigned char>(std::min(e.color.r + 55, 255)),
            static_cast<unsigned char>(std::min(e.color.g + 55, 255)),
            static_cast<unsigned char>(std::min(e.color.b + 55, 255)),
            255
        };
        DrawModelWires(e.model, e.position, e.scale, wc);
    }
}

void ModelManager::UnloadAll() {
    for (auto& e : entries)
        UnloadModel(e.model);
    entries.clear();
}
