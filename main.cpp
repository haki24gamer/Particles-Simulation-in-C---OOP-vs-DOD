#include "raylib.h"
#include <vector>
#include <iostream>

const int SCREEN_WIDTH = 1200;
const int SCREEN_HEIGHT = 800;
const int PARTICLE_COUNT = 100000; // Try increasing this to 100,000!

// --- OOP APPROACH ---
struct ParticleOOP {
    float x, y, vx, vy;
    Color color;

    void Update() {
        x += vx;
        y += vy;
        if (x <= 0 || x >= SCREEN_WIDTH) vx *= -1;
        if (y <= 0 || y >= SCREEN_HEIGHT) vy *= -1;
    }

    void Draw() {
        DrawPixel(x, y, color); 
    }
};

// --- DOD APPROACH ---
struct ParticleSystemDOD {
    std::vector<float> x, y, vx, vy;
    std::vector<Color> colors;

    void Init(int n) {
        x.resize(n); y.resize(n); vx.resize(n); vy.resize(n); colors.resize(n);
        for (int i = 0; i < n; i++) {
            x[i] = GetRandomValue(0, SCREEN_WIDTH);
            y[i] = GetRandomValue(0, SCREEN_HEIGHT);
            vx[i] = GetRandomValue(-2, 2) * 1.5f;
            vy[i] = GetRandomValue(-2, 2) * 1.5f;
            colors[i] = { (unsigned char)GetRandomValue(50, 255), 100, 200, 255 };
        }
    }

    void Update(int n) {
        for (int i = 0; i < n; i++) {
            x[i] += vx[i];
            y[i] += vy[i];
            if (x[i] <= 0 || x[i] >= SCREEN_WIDTH) vx[i] *= -1;
            if (y[i] <= 0 || y[i] >= SCREEN_HEIGHT) vy[i] *= -1;
        }
    }

    void Draw(int n) {
        for (int i = 0; i < n; i++) {
            DrawPixel(x[i], y[i], colors[i]);
        }
    }
};

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OOP vs DOD Particle Simulation");
    SetTargetFPS(0); // Uncapped FPS to see performance difference

    // Setup OOP
    std::vector<ParticleOOP> oopParticles(PARTICLE_COUNT);
    for (auto& p : oopParticles) {
        p.x = GetRandomValue(0, SCREEN_WIDTH);
        p.y = GetRandomValue(0, SCREEN_HEIGHT);
        p.vx = GetRandomValue(-2, 2) * 1.5f;
        p.vy = GetRandomValue(-2, 2) * 1.5f;
        p.color = { 200, (unsigned char)GetRandomValue(50, 255), 100, 255 };
    }

    // Setup DOD
    ParticleSystemDOD dodSystem;
    dodSystem.Init(PARTICLE_COUNT);

    bool useDOD = false;

    while (!WindowShouldClose()) {
        // Toggle mode with Space Key
        if (IsKeyPressed(KEY_SPACE)) useDOD = !useDOD;

        // UPDATE
        if (useDOD) {
            dodSystem.Update(PARTICLE_COUNT);
        } else {
            for (int i = 0; i < PARTICLE_COUNT; i++) oopParticles[i].Update();
        }

        // DRAW
        BeginDrawing();
        ClearBackground(BLACK);

        if (useDOD) {
            dodSystem.Draw(PARTICLE_COUNT);
        } else {
            for (int i = 0; i < PARTICLE_COUNT; i++) oopParticles[i].Draw();
        }

        // UI
        DrawRectangle(10, 10, 300, 120, Fade(GRAY, 0.8f));
        DrawText(useDOD ? "MODE: DOD (Data-Oriented)" : "MODE: OOP (Object-Oriented)", 20, 20, 20, useDOD ? GOLD : SKYBLUE);
        DrawText(TextFormat("Particles: %i", PARTICLE_COUNT), 20, 50, 20, WHITE);
        DrawText(TextFormat("FPS: %i", GetFPS()), 20, 80, 20, GREEN);
        DrawText("Press SPACE to toggle", 20, 105, 15, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}