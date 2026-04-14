#include "AreaLight.hpp"

AreaLight::AreaLight() : Light() {
    this->pos = vec3(0.0f);
    this->a = 0.0f; this->b = 0.0f; this->c = 0.0f;
    this->u = vec3(1.0f, 0.0f, 0.0f);
    this->v = vec3(0.0f, 0.0f, 1.0f);
    this->width = 1.0f;
    this->height = 1.0f;
    this->numSamples = 16;
}

AreaLight::AreaLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, 
                     vec3 u_dir, vec3 v_dir, float w, float h, int samples) 
    : Light(Ia, Id, Is)
{
    this->pos = posicio;
    this->a = a;
    this->b = b;
    this->c = c;
    this->u = normalize(u_dir);
    this->v = normalize(v_dir);
    this->width = w;
    this->height = h;
    this->numSamples = samples;
}

vec3 AreaLight::getRandomPoint() const {
    float randU = (static_cast<float>(rand()) / RAND_MAX) - 0.5f;
    float randV = (static_cast<float>(rand()) / RAND_MAX) - 0.5f;
    return pos + (u * (randU * width)) + (v * (randV * height));
}

vec3 AreaLight::directionFrom(vec3 point) const {
    return normalize(pos - point);
}

float AreaLight::distanceFrom(vec3 point) const {
    return distance(point, pos);
}

float AreaLight::attenuation(vec3 point) const {
    if (abs(a) < FLT_EPSILON && abs(b) < FLT_EPSILON && abs(c) < FLT_EPSILON) {
        return 1.0f;
    }
    float d = distance(point, pos);
    return 1.0f / (c * d * d + b * d + a);
}