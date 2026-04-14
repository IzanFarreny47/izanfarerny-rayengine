#include "GeometricObjects/Triangle.hpp"
#include <glm/glm.hpp>

const float EPSILON = 0.00001f;

Triangle::Triangle(){
    v0 = vec3(0.0, 0.0, 0.0);
    v1 = vec3(1.0, 0.0, 0.0);
    v2 = vec3(0.0, 1.0, 0.0);
}

Triangle::Triangle(vec3 vertex0, vec3 vertex1, vec3 vertex2)
{
    v0 = vertex0;
    v1 = vertex1;
    v2 = vertex2;
}

Triangle::Triangle(vec3 vertex0, vec3 vertex1, vec3 vertex2, vec3 color)
{
    v0 = vertex0;
    v1 = vertex1;
    v2 = vertex2;
    material = make_shared<Lambertian>(color);
}

bool Triangle::hit(Ray &raig, float tmin, float tmax, HitData &hitData) const
{
    //Aqui apliquem la formula del power point
    //primer mire la intersecció amb el pla
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    
    //amb la normal
    //La funció cross calcula el producte vectorial dels dos vectors
    vec3 N = cross(edge1, edge2);
    //dot calcula el prodicte escalar dels vectors, la direcció del raig i la normal 
    float nDotDir = dot(N, raig.direction);
    
    //si el producte es aproximat a 0, sabem que el raig és paralel al triangle, és a dir sense intersecció
    if (fabs(nDotDir) < EPSILON) 
        return false;
        
    //aqui caclulem la distancia del raig al pla 
    float d = -dot(N, v0);
    float t = -(dot(N, raig.origin) + d) / nDotDir;
    
    //mirem que estigui dins la ditancia min i max
    if (t < tmin || t > tmax)
        return false;
        
    vec3 P = raig(t);
    
    //La segona part de la formula es comprovar que el punt sigui dins
    //L'àrea d'un triangle és la meitat del mòdul del seu producte vectorial.
    
    float area_total = length(N); 
    
    //Aqui calculem els tres sub triangle sA B i C que parteixen d'un dels 3 vertex i un punt P del pla
    float area_v0 = length(cross(v1 - P, v2 - P)); //Subtriangle oposat a v0
    float area_v1 = length(cross(v2 - P, v0 - P)); //Subtriangle oposat a v1
    float area_v2 = length(cross(v0 - P, v1 - P)); //Subtriangle oposat a v2
    
    //Si la suma de les arees dels subtriangles és més gran que l'àrea total, el punt esta fora
    if ((area_v0 + area_v1 + area_v2) > (area_total + EPSILON))
        return false;
        
    //Aqui podem guardar la info pq es valid
    hitData.t = t;
    hitData.p = P;
    
    //Normalitzem la normal de manera que estigui correcament orientada, sino podriem tenir problemes de que esigui girada
    hitData.normal = normalize(N);
    hitData.mat = material;

    float inv_area_total = 1.0f / area_total;
    hitData.uv = vec2(area_v1 * inv_area_total, area_v2 * inv_area_total);
    

    return true;
}

bool Triangle::allHits(Ray &raig, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    //Un triangle pla només pot ser intersectat una vegada per un raig
    HitData hitData;
    if (hit(raig, tmin, tmax, hitData))
    {
        listHitDatas.push_back(hitData);
        return true;
    }
    return false;
}

bool Triangle::hitAny(Ray &raig, float tmin, float tmax) const
{
    //Fa exactament el mateix que hit(), però retorna ràpidament true sense omplir HitData
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    vec3 N = cross(edge1, edge2);
    
    float nDotDir = dot(N, raig.direction);
    if (fabs(nDotDir) < EPSILON) 
        return false;
        
    float d = -dot(N, v0);
    float t = -(dot(N, raig.origin) + d) / nDotDir;
    
    if (t < tmin || t > tmax)
        return false;
        
    vec3 P = raig(t);
    
    float area_total = length(N);
    float area_v0 = length(cross(v1 - P, v2 - P));
    float area_v1 = length(cross(v2 - P, v0 - P));
    float area_v2 = length(cross(v0 - P, v1 - P));
    
    if ((area_v0 + area_v1 + area_v2) > (area_total + EPSILON))
        return false;
        
    return true;
}

void Triangle::update(int frame){
    Animable::update(frame);
}

void Triangle::aplicaTG(shared_ptr<TG> t)
{
    if (dynamic_pointer_cast<TranslateTG>(t))
    {
        vec4 v0_4(v0, 1.0);
        vec4 v1_4(v1, 1.0);
        vec4 v2_4(v2, 1.0);

        v0_4 = t->getTG() * v0_4;
        v1_4 = t->getTG() * v1_4;
        v2_4 = t->getTG() * v2_4;

        v0 = vec3(v0_4.x, v0_4.y, v0_4.z);
        v1 = vec3(v1_4.x, v1_4.y, v1_4.z);
        v2 = vec3(v2_4.x, v2_4.y, v2_4.z);
    }
}

void Triangle::computeboundingBox(vec3 &min, vec3 &max) const
{   
    min = glm::min(glm::min(v0, v1), v2);
    max = glm::max(glm::max(v0, v1), v2);
    //cal minim i maxim de cada compoennt
    /*
    min.x = glm::min(glm::min(v0.x, v1.x), v2.x);
    min.y = glm::min(glm::min(v0.y, v1.y), v2.y);
    min.z = glm::min(glm::min(v0.z, v1.z), v2.z);
    
    max.x = glm::max(glm::max(v0.x, v1.x), v2.x);
    max.y = glm::max(glm::max(v0.y, v1.y), v2.y);
    max.z = glm::max(glm::max(v0.z, v1.z), v2.z);
    */
}