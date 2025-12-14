#pragma once
#include <cmath>
#include <cstdlib>
#include "vec3.h"
#include <cstdint>
#include <atomic>
#include <random>


inline std::atomic<uint64_t> g_base_seed{42};
inline std::atomic<uint64_t> g_seed_counter{0};

// for deterministic runs
inline void set_random_seed(uint64_t seed){
    g_base_seed.store(seed, std::memory_order_relaxed);
    g_seed_counter.store(0, std::memory_order_relaxed);
}

inline std::mt19937_64& tl_rng(){
    thread_local bool seeded = false;
    thread_local std::mt19937_64 gen;

    if (!seeded){
        uint64_t s = g_base_seed.load(std::memory_order_relaxed);
        uint64_t k = g_seed_counter.fetch_add(1, std::memory_order_relaxed);
        uint64_t seed = s^(0x9e3779b97f4a7c15ULL + (k << 6) + (k >> 2));
        gen.seed(seed);
        seeded = true;
    }
    return gen;

}

inline double random_double(){
    thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(tl_rng());
}

inline double random_double(double min, double max){
    return min + (max-min) * random_double();
}

inline int random_int(int min, int max){
    return static_cast<int>(random_double(min, max+1));
}

inline double degrees_to_radians(double degrees){
    const double pi = 3.1415926535897932385;
    return degrees * pi / 180.0;
}

inline vec3 random_in_unit_disk(){
    while (true){
        vec3 p(random_double(-1,1), random_double(-1,1), 0);
        if (p.length_squared() >= 1) continue;
        return p;

    }
}