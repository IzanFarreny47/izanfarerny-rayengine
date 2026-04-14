#pragma once
#include "Scene/GeometricObjects/Object.hpp"

class Box : public Object
{
public:
    Box();
    Box(vec3 min, vec3 max);

    virtual ~Box() {}

    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    virtual void update(int nframe) override;
    virtual void aplicaTG(shared_ptr<TG> tg) override;
    vec3 getMin() const;
    vec3 getMax() const;
private:
    vec3 box_min;   
    vec3 box_max;

};