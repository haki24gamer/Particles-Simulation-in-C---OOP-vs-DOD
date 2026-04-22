#pragma once
#include <chrono>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <iomanip>

// ============================================================
//  Benchmark — mesure precise du temps d'execution
// ============================================================

struct BenchmarkResult {
    std::string label;
    int         particle_count;
    double      avg_ms;       // moyenne en millisecondes
    double      median_ms;
    double      min_ms;
    double      max_ms;
    double      ns_per_particle;  // ns / particule / update (basé sur median_ms)
};

class Benchmark {
public:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    void start() {
        t0_ = Clock::now();
    }

    // Retourne le temps ecoule en millisecondes depuis start()
    double elapsed_ms() const {
        auto dt = Clock::now() - t0_;
        return std::chrono::duration<double, std::milli>(dt).count();
    }

    // Enregistre un echantillon
    void record(double ms) {
        samples_.push_back(ms);
    }

    void reserve(std::size_t n) {
        samples_.reserve(n);
    }

    // Calcule et retourne le resultat
    BenchmarkResult result(const std::string& label, int count) const {
        BenchmarkResult r;
        r.label          = label;
        r.particle_count = count;

        if (samples_.empty()) {
            r.avg_ms = 0.0;
            r.median_ms = 0.0;
            r.min_ms = 0.0;
            r.max_ms = 0.0;
            r.ns_per_particle = 0.0;
            return r;
        }

        r.avg_ms = 0.0;
        r.min_ms = samples_.front();
        r.max_ms = samples_.front();
        for (double s : samples_) {
            r.avg_ms += s;
            if (s < r.min_ms) r.min_ms = s;
            if (s > r.max_ms) r.max_ms = s;
        }
        r.avg_ms /= static_cast<double>(samples_.size());

        std::vector<double> tmp = samples_;
        std::sort(tmp.begin(), tmp.end());
        const std::size_t mid = tmp.size() / 2;
        if (tmp.size() % 2 == 0)
            r.median_ms = 0.5 * (tmp[mid - 1] + tmp[mid]);
        else
            r.median_ms = tmp[mid];

        // ns per particle per update based on median
        r.ns_per_particle = (count > 0) ? (r.median_ms * 1e6) / static_cast<double>(count) : 0.0;
        return r;
    }

    void reset() { samples_.clear(); }

    // Affiche un tableau comparatif dans le terminal
    static void print_comparison(const BenchmarkResult& aos,
                                 const BenchmarkResult& soa) {
        double speedup = (soa.median_ms > 0.0) ? (aos.median_ms / soa.median_ms) : 0.0;
        std::cout << "\n========================================\n";
        std::cout << "  BENCHMARK — " << aos.particle_count << " particules\n";
        std::cout << "========================================\n";
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "  AoS median : " << aos.median_ms << " ms  (" << aos.ns_per_particle << " ns/part)\n";
        std::cout << "  SoA median : " << soa.median_ms << " ms  (" << soa.ns_per_particle << " ns/part)\n";
        std::cout << "  Speedup    : x" << speedup << "\n";
        std::cout << "========================================\n\n";
    }

    // Exporte les resultats dans un fichier CSV
    static void export_csv(const std::string& path,
                           const std::vector<BenchmarkResult>& results) {
        std::ofstream f(path);
                f << "label,particles,avg_ms,median_ms,min_ms,max_ms,ns_per_particle\n";
        for (const auto& r : results) {
            f << r.label << ","
              << r.particle_count << ","
              << r.avg_ms << ","
                            << r.median_ms << ","
              << r.min_ms << ","
                            << r.max_ms << ","
                            << r.ns_per_particle << "\n";
        }
        std::cout << "  [CSV] Resultats exportes vers : " << path << "\n";
    }

private:
    TimePoint           t0_;
    std::vector<double> samples_;
};
