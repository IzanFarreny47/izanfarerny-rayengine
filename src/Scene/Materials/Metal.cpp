#include "Materials/Metal.hpp"

Metal::Metal(const vec3 &color) : Material(color)
{
    diffuse = color;
    shader = std::make_shared<ColorShader>(color);
}

Metal::Metal(const vec3 &a, const vec3 &d, const vec3 &s, const float k) : Material(a, d, s, k)
{
}

Metal::~Metal()
{
}

bool Metal::scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const
{
    //Aquest mateirual busca una relfrexió especular, es a dir una reflexio simetria i perfecte
    vec3 rec = r_in(t);

    vec3 inDir = normalize(r_in.direction);

    //direcció reflectida perfecte respecte a la normal
    vec3 reflected = glm::reflect(inDir, normalize(normal));

    //aquets e sle raig secundair
    r_out = Ray(rec, reflected);

    //per a latenuació utilitzem el color especular de Metal
    attenuation = specular;

    //ii retornareas true pq metal si que pot geenrar reflexió
    return true;
}

vec3 Metal::getDiffuse(vec2 uv) const
{
    return diffuse;
}
