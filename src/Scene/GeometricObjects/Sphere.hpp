#pragma once

#include "Scene/GeometricObjects/Object.hpp"
#include "Utilities/TGs/TG.hpp"
#include "Utilities/TGs/TranslateTG.hpp"
#include "Scene/GeometricObjects/Box.hpp"

class Sphere : public Object
{
public:
    Sphere();

    Sphere(vec3 cen, float r);
    Sphere(vec3 cen, float r, vec3 col);

    virtual ~Sphere() {}

    shared_ptr<Box> scene_box;

    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    virtual void update(int nframe) override;
    virtual void aplicaTG(shared_ptr<TG> tg) override;

    vec3 getCenter() { return center; };
    float getRadius() { return radius; };
    void computeboundingBox(vec3 &min, vec3 &max) const;

private:
    // Centre de l'esfera
    vec3 center;
    // Radi de l'esfera
    float radius;

    float inv_radius;
};
