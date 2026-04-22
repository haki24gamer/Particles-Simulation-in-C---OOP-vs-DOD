#pragma once
#include <vector>

// ============================================================
//  AoS — Array of Structs  (approche OOP classique)
//  Chaque particule est un objet contenant TOUTES ses données.
//  Problème : quand on met à jour les positions, le CPU charge
//  aussi la couleur, la vie, etc. → Cache Miss garanti.
// ============================================================

struct Particle {
    // --- Position ---
    float x, y;

    // --- Vitesse ---
    float vx, vy;

    // --- Propriétés ---
    float life;        // durée de vie restante (0.0 = morte)
    float mass;        // masse (influence la gravité)

    // --- Rendu ---
    float r, g, b;     // couleur RGB (0.0 - 1.0)
    float size;        // taille du point en pixels

    // Constructeur avec valeurs par défaut
    Particle();
};

// ============================================================
//  Système AoS — gère un tableau de particules OOP
// ============================================================
class AoSParticleSystem {
public:
    explicit AoSParticleSystem(int count);

    // Met à jour toutes les particules (physique + vie)
    void update(float dt);

    // Benchmark — mise à jour "physique seule" (sans respawn / sans hasard)
    void update_physics_only(float dt);

    // Remet à zéro une particule morte (respawn)
    void respawn(Particle& p);

    // Accesseur lecture seule pour le rendu
    const std::vector<Particle>& particles() const { return particles_; }

    int count() const { return static_cast<int>(particles_.size()); }

private:
    std::vector<Particle> particles_;   // ← AoS : tableau d'objets
};
