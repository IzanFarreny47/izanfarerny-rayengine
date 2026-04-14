#pragma once

#include "Scene/GeometricObjects/Object.hpp"
#include "Utilities/TGs/TG.hpp"
#include "Utilities/TGs/TranslateTG.hpp"
#include "Scene/GeometricObjects/Box.hpp"

class Triangle : public Object
{
public:
    Triangle();
    Triangle(vec3 v0, vec3 v1, vec3 v2);
    Triangle(vec3 v0, vec3 v1, vec3 v2, vec3 col);

    virtual ~Triangle() {}

    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    virtual void update(int nframe) override;
    virtual void aplicaTG(shared_ptr<TG> tg) override;

    vec3 getV0() const { return v0; };
    vec3 getV1() const { return v1; };
    vec3 getV2() const { return v2; };
    void computeboundingBox(vec3 &min, vec3 &max) const;

private:
    // Three vertices of the triangle
    vec3 v0, v1, v2;
};
