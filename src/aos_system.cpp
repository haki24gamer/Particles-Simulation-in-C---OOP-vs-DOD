#include "../include/aos_system.hpp"
#include <cstdlib>   // rand()
#include <cmath>     // fmod()

// ============================================================
//  Constantes physiques
// ============================================================
static constexpr float GRAVITY    =  98.0f;   // pixels/s²
static constexpr float WORLD_W    = 800.0f;
static constexpr float WORLD_H    = 600.0f;
static constexpr float MAX_LIFE   =   5.0f;   // secondes

// Helper : flottant aléatoire entre [lo, hi]
static float randf(float lo, float hi) {
    return lo + (hi - lo) * (static_cast<float>(rand()) / RAND_MAX);
}

// ============================================================
//  Particle — constructeur
// ============================================================
Particle::Particle() {
    x    = randf(0.0f, WORLD_W);
    y    = randf(0.0f, WORLD_H);
    vx   = randf(-60.0f,  60.0f);
    vy   = randf(-120.0f, -20.0f);
    life = randf(1.0f, MAX_LIFE);
    mass = randf(0.5f, 2.0f);
    r    = randf(0.4f, 1.0f);
    g    = randf(0.1f, 0.6f);
    b    = randf(0.0f, 0.3f);
    size = randf(2.0f, 5.0f);
}

// ============================================================
//  AoSParticleSystem
// ============================================================
AoSParticleSystem::AoSParticleSystem(int count) {
    particles_.resize(count);   // construit 'count' Particle()
}

void AoSParticleSystem::respawn(Particle& p) {
    // Repart du bas-centre de l'écran comme une fontaine
    p.x    = WORLD_W * 0.5f + randf(-20.0f, 20.0f);
    p.y    = WORLD_H - 10.0f;
    p.vx   = randf(-80.0f,  80.0f);
    p.vy   = randf(-250.0f, -100.0f);
    p.life = randf(1.5f, MAX_LIFE);
    p.mass = randf(0.5f, 2.0f);
    p.r    = randf(0.6f, 1.0f);
    p.g    = randf(0.1f, 0.5f);
    p.b    = randf(0.0f, 0.2f);
    p.size = randf(2.0f, 5.0f);
}

void AoSParticleSystem::update(float dt) {
    // --------------------------------------------------------
    //  PROBLÈME CACHE : à chaque itération le CPU charge
    //  sizeof(Particle) octets alors qu'on n'utilise que
    //  x, y, vx, vy, life, mass — r/g/b/size polluent le cache.
    // --------------------------------------------------------
    for (auto& p : particles_) {
        if (p.life <= 0.0f) {
            respawn(p);
            continue;
        }

        // Physique
        p.vy   += GRAVITY * p.mass * dt;
        p.x    += p.vx * dt;
        p.y    += p.vy * dt;
        p.life -= dt;

        // Rebond sur les bords
        if (p.x < 0.0f)      { p.x  = 0.0f;    p.vx = -p.vx * 0.6f; }
        if (p.x > WORLD_W)   { p.x  = WORLD_W; p.vx = -p.vx * 0.6f; }
        if (p.y > WORLD_H)   { p.y  = WORLD_H; p.vy = -p.vy * 0.5f; }
    }
}

void AoSParticleSystem::update_physics_only(float dt) {
    // Intégration simple, sans branches et sans respawn.
    // Objectif : mesurer uniquement le coût mémoire / calcul des champs physiques.
    for (auto& p : particles_) {
        p.vy   += GRAVITY * p.mass * dt;
        p.x    += p.vx * dt;
        p.y    += p.vy * dt;
        p.life -= dt;
    }
}