#include "GeometricObjects/Sphere.hpp"
#include <glm/gtc/constants.hpp>

Sphere::Sphere()
{
    center = vec3(0.0, 0.0, 0.0);
    radius = 1.0;
    inv_radius = 1.0f / radius;
}

Sphere::Sphere(vec3 cen, float r)
{
    center = cen;
    radius = r;
    inv_radius = 1.0f / radius;
}

Sphere::Sphere(vec3 cen, float r, vec3 color)
{
    center = cen;
    radius = r;
    material = make_shared<Lambertian>(color);
    inv_radius = 1.0f / radius;
}

bool Sphere::hit(Ray &raig, float tmin, float tmax, HitData &hitData) const
{
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction); //relació de com da'lineat esta el raig del centre de l'esfera
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c; //el discriminat el que permet es dirnos si hi ha intersecció o no
    //En cas de ser negatiu o = 0 vol dir que no toca l'esfera.
    //En cas contari se qui haurà intersecció amb l'esfera
    float inv_a = 1.0f / a;

    //El cas on hi ha hagut intersecci'amb l'esfera
    if (discriminant > 0)
    {   
        //Calculem les interseccions dentrada i sortida.
        //Moltiplioquem per inv_a, perquè resilta que es més eficient multiplicar que dividir
        float temp = (-b - sqrt(discriminant)) * inv_a;
        //Basicament mirem els dos punts, primer el d'entreada però si auqest falla o esta fora del rang mirme el de sortida
        if (temp < tmax && temp > tmin) //ah destar dintre del rang 
        {
            hitData.t = temp;
            hitData.p = raig(temp);
            //en el cas de l'esfera clar la normal és des del centre fins al punt on hi ha haugt hit
            //Aixi doncs per a normaltxarlo el dividim pel radi. AIxi acosnguim que smepre tinc vlaor positu respetce el nostre rang de treball
            hitData.normal = (hitData.p - center) * inv_radius;
            hitData.mat = material;

            //PEr aplicar la textura a l'efera busquem utlitzar el mateix que s'ha eplxicat a classe, les mateixies formules
            //i el mateix raonament
            {
                const float pi = glm::pi<float>();
                vec3 p = hitData.normal; //El pt. sobre l'esfera
                float theta = acos(glm::clamp(-p.y, -1.0f, 1.0f)); 
                float phi   = atan2(-p.z, p.x) + pi;              
                hitData.uv  = vec2(phi / (2.0f * pi), theta / pi); //normalutzació de u v
            }
            return true;
        }
        //aqui el raig de sortida
        temp = (-b + sqrt(discriminant)) * inv_a;
        if (temp < tmax && temp > tmin)
        {
            hitData.t = temp;
            hitData.p = raig(temp);
            hitData.normal = (hitData.p - center) * inv_radius;
            hitData.mat = material;

            //Aplicant la formula de geomteria esfèrica estem buscant els punts u v
            //u es el angle de longitud i v el de latitud, per aixo u es phi i v es theta
            {
                const float pi = glm::pi<float>();
                vec3 p = hitData.normal;
                float theta = acos(glm::clamp(-p.y, -1.0f, 1.0f));
                float phi   = atan2(-p.z, p.x) + pi;
                hitData.uv  = vec2(phi / (2.0f * pi), theta / pi);
            }
            return true;
        }
    }
    return false;
}

bool Sphere::allHits(Ray &raig, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    //Es fa el mateix que en el hit però enlloc de retornar només el primer hit, els reotrnar tots
    bool trobat = false;
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    float inv_a = 1.0f / a;
    if (discriminant > 0) {
        //entrada a l'esfera
        //Aqui fem pracicament el mateix que en el git
        float temp1 = (-b - sqrt(discriminant)) * inv_a;
        if (temp1 < tmax && temp1 > tmin) {
            HitData info;
            info.t = temp1;
            info.p = raig(temp1);
            info.normal = (info.p - center) * inv_radius;
            info.mat = material;
            {
                const float pi = glm::pi<float>();
                vec3 p = info.normal;
                float theta = acos(glm::clamp(-p.y, -1.0f, 1.0f));
                float phi   = atan2(-p.z, p.x) + pi;
                info.uv     = vec2(phi / (2.0f * pi), theta / pi);
            }
            //afegim el hit a la llista
            listHitDatas.push_back(info);
            trobat = true;
        }
        //sortida de l'esfera
        float temp2 = (-b + sqrt(discriminant)) * inv_a;
        if (temp2 < tmax && temp2 > tmin) {
            HitData info;
            info.t = temp2;
            info.p = raig(temp2);
            info.normal = (info.p - center) * inv_radius;
            info.mat = material;
            {
                const float pi = glm::pi<float>();
                vec3 p = info.normal;
                float theta = acos(glm::clamp(-p.y, -1.0f, 1.0f));
                float phi   = atan2(-p.z, p.x) + pi;
                info.uv     = vec2(phi / (2.0f * pi), theta / pi);
            }
            listHitDatas.push_back(info);
            trobat = true;
        }
    }
    return trobat;
}




bool Sphere::hitAny(Ray &raig, float tmin, float tmax) const
{
    //El mateix concepte que els altres dos hits però aquets només ha de tornar true o false depenent de si detecta una intersecció o no
    vec3 oc = raig.origin - center;
    float a = dot(raig.direction, raig.direction);
    float b = dot(oc, raig.direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    if (discriminant > 0)
    {
        float temp = (-b - sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            return true;
        }
        temp = (-b + sqrt(discriminant)) / a;
        if (temp < tmax && temp > tmin)
        {
            return true;
        }
    }
    return false;
}

void Sphere::update(int frame)
{
    // TODO: Cal ampliar-lo per a fer el update de l'esfera
    Animable::update(frame);
}

void Sphere::aplicaTG(shared_ptr<TG> t)
{
    if (dynamic_pointer_cast<TranslateTG>(t))
    {
        //Per ara només es fan les translacions
        vec4 c(center, 1.0);
        c = t->getTG() * c;
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
    }
    //TODO: Cal ampliar-lo per a acceptar Escalats
}
void Sphere::computeboundingBox(vec3 &min, vec3 &max) const
{
    //Aquest mètode se centra en calcular la caixa de hits de l'objecte esfera
    min = center - vec3(radius);
    max = center + vec3(radius);
}