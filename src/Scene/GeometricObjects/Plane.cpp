#include "GeometricObjects/Plane.hpp"

Plane::Plane(vec3 normal, vec3 pass_point) : Object()
{
    this->normal = normalize(normal);
    this->point = pass_point;
}

Plane::Plane(vec3 normal, float d) : Object()
{
    normal = normalize(normal);
    this->normal = normal;
    if (abs(normal.z) > DBL_EPSILON)
        this->point = vec3(0.0, 0.0, -d / normal.z);
    else if (abs(normal.y) > DBL_EPSILON)
        this->point = vec3(0.0, -d / normal.y, 0.0);
    else
        this->point = vec3(-d / normal.x, 0.0, 0.0);
}

bool Plane::hit(Ray &raig, float tmin, float tmax, HitData &info) const
{
    // Comprovem interseccio entre el pla i el raig

    // Comprovem si el normal al pla i el raig son ortogonals.
    // En aquest cas son paralels i no hi ha interseccio

    if (abs(dot(raig.direction, normal)) < DBL_EPSILON)
    {
        return false;
    }

    // En els altres casos hi haurà interseccio (si estem en el rang de min/max).
    // Cal omplir la informació del hit.

    // PLA: Ax+By+Cz+D=0
    // on A,B,C = normal

    // 1) Calculem la D = -Ax-By-Cz
    float d = -normal[0] * point[0] - normal[1] * point[1] - normal[2] * point[2];

    // 2) Imposem que la recta p+tv compleixi l'eq del pla
    // A(p1 + t*v1) + ... + D = 0
    // Aillem la t
    vec3 rp = raig.origin;
    vec3 vp = raig.direction;
    float temp = -normal[0] * rp[0] - normal[1] * rp[1] - normal[2] * rp[2] - d;
    temp /= normal[0] * vp[0] + normal[1] * vp[1] + normal[2] * vp[2];

    // Retornem false si NO estem en el rang demanat (la intersecció queda fora de [tmin, tmax])
    if (temp > tmax || temp < tmin)
    {
        return false;
    }

    // Omplim el camp de info:
    info.t = temp;
    info.p = raig(info.t);

    // La normal a un pla es la mateixa per tots els punts
    info.normal = normal;
    info.mat = material;
    return true;
}

bool Plane::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    HitData info;
    bool trobat = hit(r, tmin, tmax, info);
    if (trobat)
    {
        listHitDatas.push_back(info);
        return true;
    }
    return false;
}

//REPASSAR
bool Plane::hitAny(Ray &r, float tmin, float tmax) const
{
    // hitAny és necessari per al càlcul d'ombres (Scene::isInShadow).
    // Quan es llança un raig d'ombra des d'un punt de la superfície cap a una llum,
    // no ens interessa saber ON interseca ni quina normal té: només cal saber SI
    // hi ha algun objecte que bloqueja la llum en el rang [tmin, distToLight].
    // Per això hitAny és més eficient que hit(): no omple el HitData i retorna
    // tan aviat com detecta qualsevol intersecció.

    //si perpendicular nanai
    if (abs(dot(r.direction, normal)) < DBL_EPSILON)
    {
        return false;
    }

    //aqui apliquem la equació del pla, i comprovem si la interesecció cau dins el rang
    float d = -normal[0] * point[0] - normal[1] * point[1] - normal[2] * point[2];

    //intersecció entre l'equació del pla i la recta que seria el raig, de maner que sabem si queda o no fins el plas
    vec3 rp = r.origin;
    vec3 vp = r.direction;
    float temp = -normal[0] * rp[0] - normal[1] * rp[1] - normal[2] * rp[2] - d;
    temp /= normal[0] * vp[0] + normal[1] * vp[1] + normal[2] * vp[2];

    if (temp < tmax && temp > tmin)
    {
        return true;
    }

    return false;
}

void Plane::update(int frame)
{
    // TODO: Cal ampliar-lo per a fer el update del pla, si cal
}

void Plane::aplicaTG(shared_ptr<TG> t)
{
    if (dynamic_pointer_cast<shared_ptr<TranslateTG>>(t))
    {

        // Nomes movem el punt de pas
        vec4 newp(this->point, 1.0);
        newp = t->getTG() * newp;
        this->point.x = newp.x;
        this->point.y = newp.y;
        this->point.z = newp.z;
    }
}
