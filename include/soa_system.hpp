#pragma once
#include <vector>

// ============================================================
//  SoA — Struct of Arrays  (approche DOD)
//  Chaque propriété a son propre tableau contigu.
//  Avantage : update() ne charge QUE les données utiles
//  → cache utilisé à 100% pour le calcul physique.
// ============================================================

class SoAParticleSystem {
public:
    explicit SoAParticleSystem(int count);

    // Met à jour toutes les particules (physique + vie)
    void update(float dt);

    // Benchmark — mise à jour "physique seule" (sans respawn / sans hasard)
    void update_physics_only(float dt);

    // Remet à zéro une particule morte (respawn)
    void respawn(int i);

    int count() const { return count_; }

    // --------------------------------------------------------
    //  Données publiques — tableaux séparés par propriété.
    //  Le renderer lit directement x[], y[], r[], g[], b[]...
    //  Pas besoin de getter : la transparence est intentionnelle
    //  en DOD (pas d'encapsulation cachée).
    // --------------------------------------------------------

    // Position
    std::vector<float> x;
    std::vector<float> y;

    // Vitesse
    std::vector<float> vx;
    std::vector<float> vy;

    // Propriétés physiques
    std::vector<float> life;
    std::vector<float> mass;

    // Rendu  (jamais touchés pendant update() → dans leur propre cache line)
    std::vector<float> r;
    std::vector<float> g;
    std::vector<float> b;
    std::vector<float> size;

private:
    int count_;
};
