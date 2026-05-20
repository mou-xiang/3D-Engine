#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <string>

struct ModelEntry {
    Model model;
    Vector3 position;
    float scale;
    Color color;
};

class ModelManager {
public:
    ~ModelManager() { UnloadAll(); }

    // Load all models defined in a JSON config file
    void LoadFromJson(const char* path);

    // Draw all registered models (solid + wireframe overlay)
    void DrawAll();

    // Release all GPU resources
    void UnloadAll();

private:
    std::vector<ModelEntry> entries;
};
