#include <vector>
#include <cstdlib>

static constexpr float GRAVITY = 98.0f;
static constexpr float DT      = 1.0f / 60.0f;
static constexpr int   N       = 1'000'000;
static constexpr int   ITERS   = 300;

static float randf(float lo, float hi) {
    return lo + (hi - lo) * (static_cast<float>(rand()) / RAND_MAX);
}

int main() {
    std::srand(42);

    std::vector<float> x(N), y(N), vx(N), vy(N), life(N), mass(N);
    // r, g, b, size alloués mais jamais touchés pendant le calcul
    std::vector<float> r(N), g(N), b(N), size(N);

    for (int i = 0; i < N; ++i) {
        x[i] = randf(0, 800); y[i] = randf(0, 600);
        vx[i] = randf(-80, 80); vy[i] = randf(-250, -100);
        life[i] = randf(1.5f, 5.0f); mass[i] = randf(0.5f, 2.0f);
        r[i] = randf(0.6f, 1.0f); g[i] = randf(0.1f, 0.5f);
        b[i] = randf(0.0f, 0.2f); size[i] = randf(2.0f, 5.0f);
    }

    float* __restrict__ px    = x.data();
    float* __restrict__ py    = y.data();
    float* __restrict__ pvx   = vx.data();
    float* __restrict__ pvy   = vy.data();
    float* __restrict__ plife = life.data();
    const float* __restrict__ pmass = mass.data();

    volatile float sink = 0.0f;

    for (int iter = 0; iter < ITERS; ++iter) {
        #pragma GCC ivdep
        #pragma GCC unroll 8
        for (int i = 0; i < N; ++i) {
            pvy[i]   += pmass[i] * GRAVITY * DT;
            px[i]    += pvx[i] * DT;
            py[i]    += pvy[i] * DT;
            plife[i] -= DT;
        }
        sink += px[0];
    }

    return static_cast<int>(sink) & 0;
}
