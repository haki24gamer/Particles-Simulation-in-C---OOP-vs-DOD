#include <vector>
#include <cstdlib>
#include <cstring>

static constexpr float GRAVITY = 98.0f;
static constexpr float DT      = 1.0f / 60.0f;
static constexpr int   N       = 1'000'000;
static constexpr int   ITERS   = 300;

struct Particle {
    float x, y;
    float vx, vy;
    float life, mass;
    float r, g, b, size;  // données de rendu — polluent le cache
};

static float randf(float lo, float hi) {
    return lo + (hi - lo) * (static_cast<float>(rand()) / RAND_MAX);
}

int main() {
    std::srand(42);

    std::vector<Particle> particles(N);
    for (auto& p : particles) {
        p.x = randf(0, 800); p.y = randf(0, 600);
        p.vx = randf(-80, 80); p.vy = randf(-250, -100);
        p.life = randf(1.5f, 5.0f); p.mass = randf(0.5f, 2.0f);
        p.r = randf(0.6f, 1.0f); p.g = randf(0.1f, 0.5f);
        p.b = randf(0.0f, 0.2f); p.size = randf(2.0f, 5.0f);
    }

    volatile float sink = 0.0f;

    for (int iter = 0; iter < ITERS; ++iter) {
        for (auto& p : particles) {
            p.vy   += GRAVITY * p.mass * DT;
            p.x    += p.vx * DT;
            p.y    += p.vy * DT;
            p.life -= DT;
        }
        sink += particles[0].x;
    }

    return static_cast<int>(sink) & 0;
}
