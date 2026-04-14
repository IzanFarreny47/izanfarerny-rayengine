#pragma once

#include <vector>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <glm/glm.hpp>

#include "Scene/GeometricObjects/Object.hpp"
#include "GeometricObjects/Face.hpp"
#include "GeometricObjects/Triangle.hpp"

using namespace std;

class Mesh : public Object
{
public:
    Mesh() {};
    Mesh(const string &fileName);

    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;

    virtual void update(int nframe) override;
    virtual void aplicaTG(shared_ptr<TG> tg) override;

    virtual ~Mesh();
    glm::vec3 getBsCenter() const;
    float getBsRadius() const;

private:
    string nom;           // nom del fitxer
    vector<Face> cares;   // facees o cares de l'objecte
    vector<vec4> vertexs; // vertexs de l'objecte sense repetits
    vector<shared_ptr<Triangle>> triangles; // triangles creats a partir de les cares
    

    glm::vec3 sphere_center;
    float sphere_radius;
    void computeBSphere();
    bool hitBSphere(Ray &r, float tmin, float tmax) const;

    void load(const std::string &filename);
    void makeTriangles();
};
