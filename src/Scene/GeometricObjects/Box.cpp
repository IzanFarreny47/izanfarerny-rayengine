#include "GeometricObjects/Box.hpp"

Box::Box() {
    box_min = glm::vec3(-0.5f);
    box_max = glm::vec3(0.5f);
}

Box::Box(glm::vec3 p_min, glm::vec3 p_max) {
    box_min = p_min;
    box_max = p_max;
}


bool Box::hit(Ray &r, float tmin, float tmax, HitData &info) const {
    //Intersecció AABB
    /*
    Per a fer això el que busquem és calcular per on entre i surt el raig de la box
    per a cada eix x y i z.
    */
    int hitAxis = -1;
    bool inverted = false;
    //Aquest bucle mira pels 3 eixos, de manera que es mira per quin eix toca la llum
    for (int i = 0; i < 3; i++) {
        //Aqui es miren els punt d'entrada i sortida del raig per a cada eix
        float invD = 1.0f / r.direction[i];
        float t0 = (box_min[i] - r.origin[i]) * invD;
        float t1 = (box_max[i] - r.origin[i]) * invD;

        //Basixamern a partir d'aqui es mira si es mes petit o no per determina el maxim i el minm
        if (invD < 0.0f) std::swap(t0, t1); //EN el cas de ser negatiu, tenim la direcció dle raig mal entesa invrtida

        if (t0 > tmin) {
            tmin = t0;
            hitAxis = i;
            inverted = (invD < 0.0f);
        }
        if (t1 < tmax) {
            tmax = t1;
        }

        if (tmax <= tmin){
             return false;
        }
    }

    //En cas d'intersecció implim la informació
    info.t = tmin;
    info.p = r(info.t);
    info.mat = material;
    //S'HA DARREGLAR AIXò, HAURIA DE DEPDNRE DE QINA CARA ES TOCA NO SE FIXA
    //Aquest antiga linia no tenia en ompte les 6 cares que te una caixa
    //info.normal = glm::vec3(0, 1, 0);
    //això ho hauria de solucionar
    info.normal = glm::vec3(0);//Un vector de 3 zeros un per cada eix a 0
    if (hitAxis >= 0 && hitAxis < 3) {
        //Aqest if permet que depenent de a quin eix es toqui, la normal canvi a mb 1 si toca 0 si no
        info.normal[hitAxis] = inverted ? 1.0f : -1.0f;

        //Depenent de quina cara hem tocat, utilitzem les altres dues 
        //coordenades per interpolar un valor entre 0 i 1 per a la textura.
        if (hitAxis == 0) { //Hem tocat cara x osigui costats
            info.uv.x = (info.p.z - box_min.z) / (box_max.z - box_min.z);
            info.uv.y = (info.p.y - box_min.y) / (box_max.y - box_min.y);
        } else if (hitAxis == 1) { //caar y vertical
            info.uv.x = (info.p.x - box_min.x) / (box_max.x - box_min.x);
            info.uv.y = (info.p.z - box_min.z) / (box_max.z - box_min.z);
        } else if (hitAxis == 2) { // cara z latre horitzontal
            info.uv.x = (info.p.x - box_min.x) / (box_max.x - box_min.x);
            info.uv.y = (info.p.y - box_min.y) / (box_max.y - box_min.y);
        }
    }
    
    return true;
}

bool Box::hitAny(Ray &r, float tmin, float tmax) const {
    //eix xyz
    for (int i = 0; i < 3; i++) {
        float invD = 1.0f / r.direction[i]; //multiplicar es mes rapid que dividir
        float t0 = (box_min[i] - r.origin[i]) * invD;
        float t1 = (box_max[i] - r.origin[i]) * invD;
        //Si el raig esta viatjant cap a l'esquerra, cap a baix o 
        //cap enrere (direccio negativa), xocara primer amb la paret "maxima" i després amb la "minima".
        //El swap intercanvia els valors per garantir que $t_0$ sempre sigui
        // l'entrada i $t_1$ sempre sigui la sortida d'aquest passadís.
        if (invD < 0.0f){
             std::swap(t0, t1);
        }
        if (t0 > tmin) {// Busca l'entrada mes tardana
            tmin = t0;
        }
        if (t1 < tmax) {// Busca la sortida mes aviat
            tmax = t1;
        }
        if (tmax <= tmin){ // el raig ha sortit per una banda abans d'entrar per l'altre per tant ha fallat
            return false;
        }
    }
    return true;
}

bool Box::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const {
    float t0_max = tmin;
    float t1_min = tmax;
    int hitAxisNear = -1, hitAxisFar = -1;
    bool invertedNear = false, invertedFar = false;

    for (int i = 0; i < 3; i++) {
        float invD = 1.0f / r.direction[i];
        float t0 = (box_min[i] - r.origin[i]) * invD;
        float t1 = (box_max[i] - r.origin[i]) * invD;
        
        if (invD < 0.0f) std::swap(t0, t1);

        if (t0 > t0_max) {
            t0_max = t0;
            hitAxisNear = i; // Guardem l'eix (X=0, Y=1, Z=2) per saber la normal d'entrada
            invertedNear = (invD < 0.0f);
        }
        if (t1 < t1_min) {
            t1_min = t1;
            hitAxisFar = i; // Guardem l'eix de sortida
            invertedFar = !(invD < 0.0f); // La sortida té la normal invertida respecte a l'entrada
        }
        // Si hem sortit abans d'entrar, el raig ha fallat la capsa
        if (t1_min <= t0_max) return false;
    }

    bool trobat = false;
    // Punt d'entrada (Near)
    // Comprovem si el punt d'entrada esta dins del rang valid
    if (t0_max > tmin && t0_max < tmax) {
        HitData infoNear;              
        infoNear.t = t0_max;           // Guardem la distancia d'entrada
        infoNear.p = r(t0_max);        // Calculem les coordenades 3D exactes de l'impacte
        infoNear.mat = material;       // Guardem quin material es

        // Calculem la normal de la cara d'entrada
        infoNear.normal = glm::vec3(0);
        
        if (hitAxisNear >= 0) infoNear.normal[hitAxisNear] = invertedNear ? 1.0f : -1.0f;

        // Fiquem aquest impacte a la llista global que ens ha passat la Scene
        listHitDatas.push_back(infoNear);
        trobat = true;
    }
    // Punt de sortida (Far)
    // Comprovem si el punt de sortida està dins del rang vàlid
    if (t1_min > tmin && t1_min < tmax) {
        HitData infoFar;
        infoFar.t = t1_min;            // Guardem la distància de sortida
        infoFar.p = r(t1_min);         // Calculem el punt 3D de sortida
        infoFar.mat = material;        // És el mateix material

        // Calculem la normal de la cara per on sortim (mirarà cap a dins de la capsa)
        infoFar.normal = glm::vec3(0);

        // Establim la direcció de la normal (+1 o -1) només per a l'eix on el raig ha sortit (X, Y o Z).
        // El valor depèn de la direcció del raig perquè la fletxa apunti cap enfora de la capsa.
        if (hitAxisFar >= 0) infoFar.normal[hitAxisFar] = invertedFar ? 1.0f : -1.0f;

        // Fiquem aquest segon impacte a la llista global que ens ha passat la Scene
        listHitDatas.push_back(infoFar);
        trobat = true;
    }
    
    return trobat;
}

void Box::update(int nframe) { }

void Box::aplicaTG(shared_ptr<TG> tg) {

}
vec3 Box::getMin() const {
    return box_min;
}

vec3 Box::getMax() const {
    return box_max;
}