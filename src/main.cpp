#include <SDL2/SDL.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cstring>

#include "../include/aos_system.hpp"
#include "../include/soa_system.hpp"
#include "../include/benchmark.hpp"

// ============================================================
//  Configuration
// ============================================================
static constexpr int   WINDOW_W       = 800;
static constexpr int   WINDOW_H       = 600;
static constexpr int   PARTICLE_COUNT = 200'000;
static constexpr int   BENCH_FRAMES   = 200;   // frames par run de benchmark
static constexpr float TARGET_FPS     = 60.0f;
static constexpr float FRAME_TIME     = 1.0f / TARGET_FPS;

static constexpr int   BENCH_TRIALS     = 9;    // nombre d'échantillons
static constexpr int   BENCH_WARMUP     = 20;   // itérations non mesurées
static constexpr int   BENCH_BATCH_ITERS= 10;   // itérations par échantillon (réduit l'overhead du timer)
static constexpr unsigned BENCH_SEED_BASE = 12345u;

// ============================================================
//  Modes de l'application
// ============================================================
enum class Mode { AOS, SOA, BENCHMARK };

// ============================================================
//  Rendu AoS
// ============================================================
static void render_aos(SDL_Renderer* ren, const AoSParticleSystem& sys) {
    for (const auto& p : sys.particles()) {
        if (p.life <= 0.0f) continue;
        // Fade selon la vie restante
        float alpha = p.life / 5.0f;
        SDL_SetRenderDrawColor(ren,
            static_cast<Uint8>(p.r * 255),
            static_cast<Uint8>(p.g * 255),
            static_cast<Uint8>(p.b * 255),
            static_cast<Uint8>(alpha * 200 + 55));
        SDL_Rect rect = {
            static_cast<int>(p.x - p.size * 0.5f),
            static_cast<int>(p.y - p.size * 0.5f),
            static_cast<int>(p.size),
            static_cast<int>(p.size)
        };
        SDL_RenderFillRect(ren, &rect);
    }
}

// ============================================================
//  Rendu SoA
// ============================================================
static void render_soa(SDL_Renderer* ren, const SoAParticleSystem& sys) {
    int n = sys.count();
    for (int i = 0; i < n; ++i) {
        if (sys.life[i] <= 0.0f) continue;
        float alpha = sys.life[i] / 5.0f;
        SDL_SetRenderDrawColor(ren,
            static_cast<Uint8>(sys.r[i] * 255),
            static_cast<Uint8>(sys.g[i] * 255),
            static_cast<Uint8>(sys.b[i] * 255),
            static_cast<Uint8>(alpha * 200 + 55));
        SDL_Rect rect = {
            static_cast<int>(sys.x[i] - sys.size[i] * 0.5f),
            static_cast<int>(sys.y[i] - sys.size[i] * 0.5f),
            static_cast<int>(sys.size[i]),
            static_cast<int>(sys.size[i])
        };
        SDL_RenderFillRect(ren, &rect);
    }
}

// ============================================================
//  HUD — affiche le mode et le FPS
// ============================================================
static void draw_hud(SDL_Renderer* ren, Mode mode, float fps,
                     double update_ms, int particles) {
    // Barre de statut en haut (fond semi-transparent)
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
    SDL_Rect bar = { 0, 0, WINDOW_W, 36 };
    SDL_RenderFillRect(ren, &bar);

    // Indicateur de mode (carré coloré)
    SDL_SetRenderDrawColor(ren,
        mode == Mode::AOS ? 220 : 50,
        mode == Mode::AOS ? 80  : 200,
        50, 255);
    SDL_Rect indicator = { 8, 8, 20, 20 };
    SDL_RenderFillRect(ren, &indicator);

    // Note : le texte SDL2 pur nécessite SDL_ttf.
    // Pour garder 0 dépendances externes, on affiche les infos
    // dans le titre de la fenêtre plutôt que dans la scène.
    (void)fps; (void)update_ms; (void)particles;
}

// ============================================================
//  Mise à jour du titre de la fenêtre
// ============================================================
static void update_title(SDL_Window* win, Mode mode,
                         float fps, double update_ms) {
    std::string label = (mode == Mode::AOS) ? "[AoS - OOP]" :
                        (mode == Mode::SOA) ? "[SoA - DOD]" : "[BENCHMARK]";
    char buf[128];
    snprintf(buf, sizeof(buf),
             "Particle DOD  %s  |  %.1f FPS  |  update: %.3f ms  |  [A]=AoS  [S]=SoA  [B]=Bench",
             label.c_str(), fps, update_ms);
    SDL_SetWindowTitle(win, buf);
}

// ============================================================
//  Run benchmark complet (sans affichage) et export CSV
// ============================================================
static void run_benchmark(SDL_Window* win) {
    if (win) {
        SDL_SetWindowTitle(win, "Benchmark (physique seule) en cours... patience !");
    }

    std::vector<BenchmarkResult> results;
    std::vector<int> counts = { 500'000, 1'000'000, 5'000'000, 10'000'000 };

    Benchmark bench_aos;
    Benchmark bench_soa;

    for (int n : counts) {
        bench_aos.reset();
        bench_soa.reset();
        bench_aos.reserve(BENCH_TRIALS);
        bench_soa.reserve(BENCH_TRIALS);

        for (int t = 0; t < BENCH_TRIALS; ++t) {
            const unsigned seed = BENCH_SEED_BASE + static_cast<unsigned>(t);

            auto measure_aos = [&]() {
                std::srand(seed);
                AoSParticleSystem sys(n);
                for (int i = 0; i < BENCH_WARMUP; ++i)
                    sys.update_physics_only(FRAME_TIME);

                bench_aos.start();
                for (int i = 0; i < BENCH_BATCH_ITERS; ++i)
                    sys.update_physics_only(FRAME_TIME);
                const double ms = bench_aos.elapsed_ms() / static_cast<double>(BENCH_BATCH_ITERS);
                bench_aos.record(ms);
            };

            auto measure_soa = [&]() {
                std::srand(seed);
                SoAParticleSystem sys(n);
                for (int i = 0; i < BENCH_WARMUP; ++i)
                    sys.update_physics_only(FRAME_TIME);

                bench_soa.start();
                for (int i = 0; i < BENCH_BATCH_ITERS; ++i)
                    sys.update_physics_only(FRAME_TIME);
                const double ms = bench_soa.elapsed_ms() / static_cast<double>(BENCH_BATCH_ITERS);
                bench_soa.record(ms);
            };

            // Alterne l'ordre AoS/SoA pour réduire les biais (boost/thermique/cache)
            if ((t % 2) == 0) {
                measure_aos();
                measure_soa();
            } else {
                measure_soa();
                measure_aos();
            }
        }

        results.push_back(bench_aos.result("AoS_physics", n));
        results.push_back(bench_soa.result("SoA_physics", n));

        Benchmark::print_comparison(results[results.size() - 2],
                                    results[results.size() - 1]);
    }

    Benchmark::export_csv("results/benchmark.csv", results);

    // En mode interactif, on réinitialise le RNG pour ne pas figer
    // la simulation sur une séquence déterministe après le benchmark.
    if (win) {
        std::srand(static_cast<unsigned>(time(nullptr)));
    }
}

static bool has_arg(int argc, char** argv, const char* arg) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], arg) == 0)
            return true;
    }
    return false;
}

// ============================================================
//  main
// ============================================================
int main(int argc, char** argv) {
    // Mode headless: ./particle_dod --bench
    if (has_arg(argc, argv, "--bench")) {
        std::srand(BENCH_SEED_BASE);
        run_benchmark(nullptr);
        return 0;
    }

    srand(static_cast<unsigned>(time(nullptr)));

    // --- Init SDL2 ---
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow(
        "Particle DOD",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_W, WINDOW_H,
        SDL_WINDOW_SHOWN);
    if (!win) {
        std::cerr << "SDL_CreateWindow: " << SDL_GetError() << "\n";
        return 1;
    }

    // SDL_RENDERER_ACCELERATED = GPU, PRESENTVSYNC = sync 60fps
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) {
        std::cerr << "SDL_CreateRenderer: " << SDL_GetError() << "\n";
        return 1;
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    // --- Systèmes de particules ---
    AoSParticleSystem aos_sys(PARTICLE_COUNT);
    SoAParticleSystem soa_sys(PARTICLE_COUNT);

    // --- Boucle principale ---
    Mode   mode      = Mode::SOA;
    bool   running   = true;
    float  fps       = 0.0f;
    double update_ms = 0.0f;

    Benchmark bench;
    Uint32 last_ticks = SDL_GetTicks();

    while (running) {
        // Delta time
        Uint32 now   = SDL_GetTicks();
        float  dt    = (now - last_ticks) / 1000.0f;
        last_ticks   = now;
        dt = (dt > 0.05f) ? 0.05f : dt;   // cap à 50ms

        // --- Événements ---
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN) {
                switch (ev.key.keysym.sym) {
                    case SDLK_a: mode = Mode::AOS; break;
                    case SDLK_s: mode = Mode::SOA; break;
                    case SDLK_b:
                        run_benchmark(win);
                        mode = Mode::SOA;
                        break;
                    case SDLK_ESCAPE: running = false; break;
                }
            }
        }

        // --- Update ---
        bench.start();
        if (mode == Mode::AOS)
            aos_sys.update(dt);
        else if (mode == Mode::SOA)
            soa_sys.update(dt);
        update_ms = bench.elapsed_ms();

        fps = (dt > 0.0f) ? (1.0f / dt) : 0.0f;

        // --- Rendu ---
        SDL_SetRenderDrawColor(ren, 10, 10, 20, 255);
        SDL_RenderClear(ren);

        if (mode == Mode::AOS)
            render_aos(ren, aos_sys);
        else if (mode == Mode::SOA)
            render_soa(ren, soa_sys);

        draw_hud(ren, mode, fps, update_ms, PARTICLE_COUNT);
        SDL_RenderPresent(ren);

        update_title(win, mode, fps, update_ms);
    }

    // --- Cleanup ---
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}