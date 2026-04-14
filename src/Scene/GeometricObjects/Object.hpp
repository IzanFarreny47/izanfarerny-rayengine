#pragma once

#include "Utilities/Hittable.hpp"
#include "Utilities/Animable.hpp"

#include "Scene/Materials/Material.hpp"
#include "Scene/Materials/Lambertian.hpp"

using namespace std;

// Es la classe base de tots els objectes a renderitzar
// implementa dues interficies: Hittable i Animable

class Object : public Hittable, public Animable
{
public:
  Object();
  virtual ~Object() {};

  // Metodes a implementar en les classes filles: son  metodes abstractes
  virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override = 0;
  virtual bool hitAny(Ray &r, float tmin, float tmax) const override = 0;
  virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override = 0;


  virtual void update(int nframe) override = 0;
  virtual void aplicaTG(shared_ptr<TG>) override = 0;

  void setMaterial(shared_ptr<Material> m);
  shared_ptr<Material> getMaterial();

protected:
  shared_ptr<Material> material; // Material de l'objecte
};
