#include <iostream>
#include <vector>
#include <chrono>
#include <string>

// --- OOP APPROACH ---
struct ParticleOOP {
    float x, y, vx, vy;

    void update() {
        x += vx;
        y += vy;
    }
};

// --- DOD APPROACH ---
struct ParticleSystemDOD {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> vx;
    std::vector<float> vy;

    void update(int n) {
        for (int i = 0; i < n; ++i) {
            x[i] += vx[i];
            y[i] += vy[i];
        }
    }
};

int main() {
    const int N = 1000000000; // 1 Million particles
    const int iterations = 1000;

    // --- SETUP OOP ---
    std::vector<ParticleOOP> oopParticles(N, {0.0f, 0.0f, 1.0f, 1.1f});

    // --- SETUP DOD ---
    ParticleSystemDOD dodParticles;
    dodParticles.x.resize(N, 0.0f);
    dodParticles.y.resize(N, 0.0f);
    dodParticles.vx.resize(N, 1.0f);
    dodParticles.vy.resize(N, 1.1f);

    std::cout << "Starting simulation with " << N << " particles..." << std::endl;

    // --- BENCHMARK OOP ---
    auto startOOP = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        for (int j = 0; j < N; ++j) {
            oopParticles[j].update();
        }
    }
    auto endOOP = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diffOOP = endOOP - startOOP;

    // --- BENCHMARK DOD ---
    auto startDOD = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        dodParticles.update(N);
    }
    auto endDOD = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diffDOD = endDOD - startDOD;

    // --- RESULTS ---
    std::cout << "OOP Time: " << diffOOP.count() << " seconds" << std::endl;
    std::cout << "DOD Time: " << diffDOD.count() << " seconds" << std::endl;
    std::cout << "DOD is " << diffOOP.count() / diffDOD.count() << "x faster." << std::endl;

    return 0;
}