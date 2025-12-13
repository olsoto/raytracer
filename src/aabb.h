#pragma once
#include <algorithm>
#include "ray.h"


class aabb{
public:
    aabb() {}
    aabb(const vec3& a, const vec3& b) : minimum(a), maximum(b){
        pad_to_minimums();
    }

    const vec3& min() const { return minimum; }
    const vec3& max() const { return maximum; }

    bool hit(const ray& r, double t_min, double t_max) const {
        for (int a=0; a<3; a++) {
            double invD = 1.0 / r.direction()[a];
            double t0 = (min()[a] - r.origin()[a]) * invD;
            double t1 = (max()[a] - r.origin()[a]) * invD;

            if (invD < 0.0) std::swap(t0, t1);
            t_min = t0 > t_min ? t0 : t_min;
            t_max = t1 < t_max ? t1 : t_max;
            if (t_max <= t_min) return false;
        }
        return true;

    }

    void pad_to_minimums(){
        const double delta = 0.0001;

        for (int axis=0; axis<3; axis++){
            double minv = minimum[axis];
            double maxv = maximum[axis];
            if ((maxv-minv) < delta) {
                double mid = 0.5*(minv+maxv);
                minimum[axis] = mid - 0.5*delta;
                maximum[axis] = mid + 0.5*delta;
            }

        }
    }

private:
    vec3 minimum;
    vec3 maximum;
};

// helper
inline aabb surrounding_box(aabb box0, aabb box1) {
    vec3 small(
        std::min(box0.min().x(), box1.min().x()),
        std::min(box0.min().y(), box1.min().y()),
        std::min(box0.min().z(), box1.min().z())
    );
    vec3 big(
        std::max(box0.max().x(), box1.max().x()),
        std::max(box0.max().y(), box1.max().y()),
        std::max(box0.max().z(), box1.max().z())
    );
    return aabb(small, big);

}