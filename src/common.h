#pragma once
#include <cmath>
#include <cstdlib>
#include "vec3.h"


inline double random_double(){
    return rand()/(RAND_MAX+1.0);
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