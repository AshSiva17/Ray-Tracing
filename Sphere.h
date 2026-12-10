#ifndef SPHERE_H
#define SPHERE_H

#include "Ray.h"

#include <cmath>
#include <memory>

using namespace std;
class Material;

class HitResult {
public:
    HitResult() { m_isHit = false; };
    bool m_isHit;
    Vector3D m_hitPos;
    Vector3D m_hitNormal;
    shared_ptr<Material> m_hitMaterial;
    float m_t;
};


class Sphere {
    
public:
    Sphere() {}
    Sphere(Vector3D center, float r, shared_ptr<Material> m)
    {
        m_center = center;
        m_radius = r;
        m_pMaterial = m;
    }
    HitResult hit(Ray& r, float min_t, float max_t);

    public:
    Vector3D m_center;
    float m_radius;
    shared_ptr<Material> m_pMaterial;
};


//test if ray hits this sphere within range min_t and max_t
HitResult Sphere::hit(Ray& ray, float min_t, float max_t)
{
    HitResult hit_result;
    const Vector3D offset = ray.origin() - m_center;
    const Vector3D direction = ray.direction();

    const float a = dot(direction, direction);
    const float b = 2.0f * dot(offset, direction);
    const float c = dot(offset, offset) - m_radius * m_radius;
    const float discriminant = b * b - 4.0f * a * c;
    if (a == 0.0f || discriminant < 0.0f)
        return hit_result;

    // Try the closer intersection first.
    const float root = std::sqrt(discriminant);
    float t = (-b - root) / (2.0f * a);
    if (t < min_t || t > max_t)
    {
        t = (-b + root) / (2.0f * a);
        if (t < min_t || t > max_t)
            return hit_result;
    }

    hit_result.m_isHit = true;
    hit_result.m_t = t;
    hit_result.m_hitPos = ray.at(t);
    hit_result.m_hitNormal = (hit_result.m_hitPos - m_center) / m_radius;
    hit_result.m_hitMaterial = m_pMaterial;
    return hit_result;
}

#endif
