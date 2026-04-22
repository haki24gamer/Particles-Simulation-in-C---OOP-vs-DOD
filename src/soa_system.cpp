#include "../include/soa_system.hpp"
#include <cstdlib>
#include <cmath>

// ============================================================
//  Constantes physiques (identiques à AoS pour comparaison équitable)
// ============================================================
static constexpr float GRAVITY  =  98.0f;
static constexpr float WORLD_W  = 800.0f;
static constexpr float WORLD_H  = 600.0f;
static constexpr float MAX_LIFE =   5.0f;

static float randf(float lo, float hi) {
    return lo + (hi - lo) * (static_cast<float>(rand()) / RAND_MAX);
}

// ============================================================
//  SoAParticleSystem — constructeur
// ============================================================
SoAParticleSystem::SoAParticleSystem(int count) : count_(count) {
    // Alloue chaque tableau séparément — contigu par propriété
    x.resize(count);   y.resize(count);
    vx.resize(count);  vy.resize(count);
    life.resize(count); mass.resize(count);
    r.resize(count);   g.resize(count);
    b.resize(count);   size.resize(count);

    for (int i = 0; i < count; ++i)
        respawn(i);
}

// ============================================================
//  respawn — réinitialise la particule i
// ============================================================
void SoAParticleSystem::respawn(int i) {
    x[i]    = WORLD_W * 0.5f + randf(-20.0f, 20.0f);
    y[i]    = WORLD_H - 10.0f;
    vx[i]   = randf(-80.0f,  80.0f);
    vy[i]   = randf(-250.0f, -100.0f);
    life[i] = randf(1.5f, MAX_LIFE);
    mass[i] = randf(0.5f, 2.0f);
    r[i]    = randf(0.6f, 1.0f);
    g[i]    = randf(0.1f, 0.5f);
    b[i]    = randf(0.0f, 0.2f);
    size[i] = randf(2.0f, 5.0f);
}

// ============================================================
//  update — le cœur du DOD
// ============================================================
void SoAParticleSystem::update(float dt) {
    // --------------------------------------------------------
    //  ÉTAPE 1 — Physique pure : x, y, vx, vy, life, mass
    //  Ces 6 tableaux tiennent ensemble dans le cache L1/L2.
    //  r[], g[], b[], size[] ne sont PAS touchés ici.
    // --------------------------------------------------------
    for (int i = 0; i < count_; ++i) {
        vy[i]   += GRAVITY * mass[i] * dt;
        x[i]    += vx[i] * dt;
        y[i]    += vy[i] * dt;
        life[i] -= dt;
    }

    // --------------------------------------------------------
    //  ÉTAPE 2 — Rebonds (uniquement x, y, vx, vy)
    // --------------------------------------------------------
    for (int i = 0; i < count_; ++i) {
        if (x[i] < 0.0f)    { x[i] = 0.0f;    vx[i] = -vx[i] * 0.6f; }
        if (x[i] > WORLD_W) { x[i] = WORLD_W; vx[i] = -vx[i] * 0.6f; }
        if (y[i] > WORLD_H) { y[i] = WORLD_H; vy[i] = -vy[i] * 0.5f; }
    }

    // --------------------------------------------------------
    //  ÉTAPE 3 — Respawn des particules mortes (batch séparé)
    //  C'est seulement ici qu'on touche r[], g[], b[], size[].
    //  Les étapes 1 et 2 sont déjà terminées → pas de pollution.
    // --------------------------------------------------------
    for (int i = 0; i < count_; ++i) {
        if (life[i] <= 0.0f)
            respawn(i);
    }
}

void SoAParticleSystem::update_physics_only(float dt) {
    // Utiliser des pointeurs restrict pour garantir au compilateur
    // qu'il n'y a pas d'aliasing (superposition mémoire)
    // Permet une vectorisation (SIMD) optimale
    float* __restrict__ px = x.data();
    float* __restrict__ py = y.data();
    float* __restrict__ pvx = vx.data();
    float* __restrict__ pvy = vy.data();
    float* __restrict__ plife = life.data();
    const float* __restrict__ pmass = mass.data();

    // Intégration simple, sans branches et sans respawn.
    // Objectif : mesurer uniquement le coût mémoire / calcul des champs physiques.
    const float grav_dt = GRAVITY * dt;
    
    #pragma GCC ivdep
    #pragma GCC unroll 8
    for (int i = 0; i < count_; ++i) {
        pvy[i]   += pmass[i] * grav_dt;
        px[i]    += pvx[i] * dt;
        py[i]    += pvy[i] * dt;
        plife[i] -= dt;
    }
}