#pragma once
#include "raylib.h"
#include "raymath.h"
#include <cmath>

class CameraController {
public:
    void Init(Vector3 pos, Vector3 target, Vector3 up = { 0, 1, 0 }) {
        camera.position = pos;
        camera.target = target;
        camera.up = up;
        camera.fovy = 60.0f;
        camera.projection = CAMERA_PERSPECTIVE;
    }

    void Update() {
        // Mouse look
        Vector2 delta = GetMouseDelta();
        const float sensitivity = 0.003f;

        Vector3 fwd = Vector3Normalize(Vector3Subtract(camera.target, camera.position));

        // Yaw
        Matrix yawMat = MatrixRotate(camera.up, -delta.x * sensitivity);
        fwd = Vector3Transform(fwd, yawMat);
        fwd = Vector3Normalize(fwd);

        Vector3 rgt = Vector3Normalize(Vector3CrossProduct(fwd, camera.up));

        // Pitch
        Matrix pitchMat = MatrixRotate(rgt, -delta.y * sensitivity);
        Vector3 pitched = Vector3Transform(fwd, pitchMat);
        pitched = Vector3Normalize(pitched);

        if (std::fabs(Vector3DotProduct(pitched, camera.up)) < 0.99f)
            fwd = pitched;

        camera.target = Vector3Add(camera.position, fwd);

        // Recompute directions
        fwd = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
        rgt = Vector3Normalize(Vector3CrossProduct(fwd, camera.up));

        // Keyboard movement
        float speed = 8.0f * GetFrameTime();
        Vector3 move = {};

        if (IsKeyDown(KEY_W)) move = Vector3Add(move, fwd);
        if (IsKeyDown(KEY_S)) move = Vector3Subtract(move, fwd);
        if (IsKeyDown(KEY_A)) move = Vector3Subtract(move, rgt);
        if (IsKeyDown(KEY_D)) move = Vector3Add(move, rgt);
        if (IsKeyDown(KEY_SPACE)) move = Vector3Add(move, camera.up);
        if (IsKeyDown(KEY_LEFT_SHIFT)) move = Vector3Subtract(move, camera.up);

        if (Vector3LengthSqr(move) > 0.0f) {
            move = Vector3Scale(Vector3Normalize(move), speed);
            camera.position = Vector3Add(camera.position, move);
            camera.target = Vector3Add(camera.target, move);
        }

        // Scroll zoom
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            Vector3 dir = Vector3Subtract(camera.target, camera.position);
            float dist = Vector3Length(dir);
            float newDist = Clamp(dist * (1.0f - wheel * 0.1f), 0.5f, 50.0f);
            dir = Vector3Scale(Vector3Normalize(dir), newDist);
            camera.position = Vector3Subtract(camera.target, dir);
        }
    }

    Camera3D& GetCamera() { return camera; }

private:
    Camera3D camera = {};
};
