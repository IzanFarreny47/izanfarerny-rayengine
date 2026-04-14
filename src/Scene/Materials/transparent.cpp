#include "Materials/Transparent.hpp"

Transparent::Transparent(const vec3 &color) : Material(color)
{
    diffuse = color;
    shader = std::make_shared<ColorShader>(color);
}

Transparent::Transparent(const vec3 &a, const vec3 &d, const vec3 &s, const float k, float kt, float nu_t)
    : Material(a, d, s, k), kt(kt), nu_t(nu_t)
{
}

Transparent::~Transparent() {}

bool Transparent::scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const
{   
    //Tenim el punt exacte de impacte sobre l'objecte
    vec3 rec = r_in(t);

    vec3 inDir = normalize(r_in.direction);
    vec3 N = normalize(normal);

    //Busquem saber si el reaig esta entrant o surtint de l'obkjecte
    float cosTheta = dot(-inDir, N);

    // eta es l'index relatiu que cal per a sbaer quant ha de refractar
    // eta és el medi origen / medi desti.
    float eta;

    //outNormal es la normal orientada cap al medi de sortida del raig.
    //es important orientar correctament per a poder reflectar de manera bona
    vec3 outNormal;

    if (cosTheta > 0.0f) {
        //Cas entrant: aire (n=1) i material (n=nu_t).
        eta = 1.0f / nu_t;
        outNormal = N;
    } else {
        //l'enrevés
        eta = nu_t;
        outNormal = -N;
        //Passem cosTheta a positiu per consistencia (angle amb la normal orientada).
        cosTheta = -cosTheta;
    }
    //Aqui amb les dades anteriors ja busuem calcular el raig refractat

    vec3 refracted = glm::refract(inDir, outNormal, eta);

    if (glm::dot(refracted, refracted) < 0.0001f) {
        //No hi ha refrecció, de mnaer que no pot sortir cap raig transmés i reflecim de manera especular
        vec3 reflected = glm::reflect(inDir, outNormal);

        //evitem acne
        r_out = Ray(rec + outNormal * 0.001f, reflected);

        //En aquest cas, ponderem amb el color especular del material.
        attenuation = specular;
    } else {
        //En cas cntrai si que hi ha refracció, generem el raig transmès
        //evitem acne sumant una mica de normal orientada a la posició d'origen del raig
        r_out = Ray(rec - outNormal * 0.001f, normalize(refracted));

        attenuation = vec3(kt);
    }

    //Generat el rag secundair
    return true;
}

vec3 Transparent::getDiffuse(vec2 uv) const
{
    return diffuse;
}