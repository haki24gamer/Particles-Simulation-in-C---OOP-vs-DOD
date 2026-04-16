#include "raylib.h"
#include <vector>
#include <chrono>

const int SCREEN_WIDTH = 1400;
const int SCREEN_HEIGHT = 850;
const int VIRTUAL_WIDTH = 900;  // Zone de simulation
const int ZOOM_WIDTH = 500;     // Zone de loupe
const int PARTICLE_COUNT = 100000;

// --- STRUCTURES ---
struct ParticleOOP {
    Vector2 pos; Vector2 vel;
    void Update() {
        pos.x += vel.x; pos.y += vel.y;
        if (pos.x <= 0 || pos.x >= VIRTUAL_WIDTH) vel.x *= -1;
        if (pos.y <= 0 || pos.y >= SCREEN_HEIGHT) vel.y *= -1;
        for(int i=0; i<100; i++) { vel.x = (vel.x * 1.0001f) / 1.0001f; }    }
};

struct ParticleSystemDOD {
    std::vector<float> x, y, vx, vy;
    void Update(int n) {
        for (int i = 0; i < n; i++) {
            x[i] += vx[i]; y[i] += vy[i];
            if (x[i] <= 0 || x[i] >= VIRTUAL_WIDTH) vx[i] *= -1;
            if (y[i] <= 0 || y[i] >= SCREEN_HEIGHT) vy[i] *= -1;
            for(int j=0; j<100; j++) { vx[i] = (vx[i] * 1.0001f) / 1.0001f; } // Charge CPU
        }
    }
};

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "PROJET : OOP vs DOD - Analyse de Performance");
    SetTargetFPS(0);

    // Initialisation des données
    std::vector<ParticleOOP> oopParticles(PARTICLE_COUNT);
    ParticleSystemDOD dod;
    dod.x.resize(PARTICLE_COUNT); dod.y.resize(PARTICLE_COUNT);
    dod.vx.resize(PARTICLE_COUNT); dod.vy.resize(PARTICLE_COUNT);

    for(int i=0; i<PARTICLE_COUNT; i++) {
        float px = GetRandomValue(0, VIRTUAL_WIDTH);
        float py = GetRandomValue(0, SCREEN_HEIGHT);
        float vx = (float)GetRandomValue(-100, 100) / 40.0f;
        float vy = (float)GetRandomValue(-100, 100) / 40.0f;
        oopParticles[i] = { {px, py}, {vx, vy} };
        dod.x[i] = px; dod.y[i] = py; dod.vx[i] = vx; dod.vy[i] = vy;
    }

    // Variables de mesure
    bool useDOD = false;
    double currentAvg = 0, accumulator = 0;
    int frames = 0;
    double bestOOPTime = 0, bestDODTime = 0;
    int bestOOPFPS = 0, bestDODFPS = 0;

    Camera2D zoomCam = { { ZOOM_WIDTH/2.0f, SCREEN_HEIGHT/2.0f }, { VIRTUAL_WIDTH/2.0f, SCREEN_HEIGHT/2.0f }, 0.0f, 8.0f };

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) { 
            useDOD = !useDOD; 
            accumulator = 0; frames = 0; 
        }

        // --- MESURE ---
        auto start = std::chrono::high_resolution_clock::now();
        if (useDOD) dod.Update(PARTICLE_COUNT);
        else for (int i = 0; i < PARTICLE_COUNT; i++) oopParticles[i].Update();
        auto end = std::chrono::high_resolution_clock::now();

        accumulator += std::chrono::duration<double, std::milli>(end - start).count();
        if (++frames >= 60) {
            currentAvg = accumulator / 60.0;
            if (useDOD) { bestDODTime = currentAvg; bestDODFPS = GetFPS(); }
            else { bestOOPTime = currentAvg; bestOOPFPS = GetFPS(); }
            accumulator = 0; frames = 0;
        }

        BeginDrawing();
        ClearBackground(GetColor(0x181818FF));

        // --- 1. VUE GLOBALE ---
        BeginScissorMode(0, 0, VIRTUAL_WIDTH, SCREEN_HEIGHT);
            if (useDOD) for (int i=0; i<PARTICLE_COUNT; i++) DrawPixel(dod.x[i], dod.y[i], GOLD);
            else for (int i=0; i<PARTICLE_COUNT; i++) DrawPixel(oopParticles[i].pos.x, oopParticles[i].pos.y, SKYBLUE);
            DrawRectangleLines(zoomCam.target.x - 30, zoomCam.target.y - 30, 60, 60, WHITE);
            DrawText("VUE GLOBALE", 20, SCREEN_HEIGHT - 40, 20, LIGHTGRAY);
        EndScissorMode();

        // --- 2. LOUPE (ZOOM) ---
        BeginScissorMode(VIRTUAL_WIDTH, 250, ZOOM_WIDTH, SCREEN_HEIGHT - 250);
            DrawRectangle(VIRTUAL_WIDTH, 250, ZOOM_WIDTH, SCREEN_HEIGHT - 250, BLACK);
            BeginMode2D(zoomCam);
                if (useDOD) for (int i=0; i<PARTICLE_COUNT; i++) DrawPixel(dod.x[i], dod.y[i], GOLD);
                else for (int i=0; i<PARTICLE_COUNT; i++) DrawPixel(oopParticles[i].pos.x, oopParticles[i].pos.y, SKYBLUE);
            EndMode2D();
            DrawRectangleLines(VIRTUAL_WIDTH + 1, 251, ZOOM_WIDTH - 2, SCREEN_HEIGHT - 252, WHITE);
            DrawText("LOUPE TEMPS RÉEL (x8)", VIRTUAL_WIDTH + 20, 270, 20, WHITE);
        EndScissorMode();

        // --- 3. DASHBOARD (TABLEAU DE BORD) ---
        DrawRectangle(VIRTUAL_WIDTH, 0, ZOOM_WIDTH, 250, GetColor(0x252525FF));
        DrawText("TABLEAU DE BORD", VIRTUAL_WIDTH + 100, 15, 25, LIGHTGRAY);
        DrawLine(VIRTUAL_WIDTH + 20, 50, SCREEN_WIDTH - 20, 50, GRAY);

        // Colonne OOP
        DrawText("MODE OOP", VIRTUAL_WIDTH + 40, 70, 20, SKYBLUE);
        DrawText(TextFormat("Temps: %.4f ms", bestOOPTime), VIRTUAL_WIDTH + 40, 100, 18, WHITE);
        DrawText(TextFormat("FPS: %i", bestOOPFPS), VIRTUAL_WIDTH + 40, 125, 18, WHITE);

        // Colonne DOD
        DrawText("MODE DOD", VIRTUAL_WIDTH + 280, 70, 20, GOLD);
        DrawText(TextFormat("Temps: %.4f ms", bestDODTime), VIRTUAL_WIDTH + 280, 100, 18, WHITE);
        DrawText(TextFormat("FPS: %i", bestDODFPS), VIRTUAL_WIDTH + 280, 125, 18, WHITE);

        // Comparaison
        if (bestDODTime > 0 && bestOOPTime > 0) {
            float speedup = bestOOPTime / bestDODTime;
            DrawRectangle(VIRTUAL_WIDTH + 40, 170, ZOOM_WIDTH - 80, 50, DARKGREEN);
            DrawText(TextFormat("DOD est %.2fx plus rapide", speedup), VIRTUAL_WIDTH + 85, 185, 22, WHITE);
        }

        // Mode Actuel
        DrawCircle(25, 25, 10, useDOD ? GOLD : SKYBLUE);
        DrawText(useDOD ? "ACTIF: DOD" : "ACTIF: OOP", 45, 15, 20, WHITE);
        DrawText("Appuyez sur ESPACE pour changer", 20, 50, 16, GRAY);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}