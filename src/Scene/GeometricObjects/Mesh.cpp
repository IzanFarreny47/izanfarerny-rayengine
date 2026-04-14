#include "GeometricObjects/Mesh.hpp"
#include <glm/gtc/constants.hpp> 

Mesh::Mesh(const string &fileName) : Object()
{
    nom = fileName;
    load(fileName);
    //A
    makeTriangles();
    computeBSphere();
}

Mesh::~Mesh()
{
    if (cares.size() > 0)
        cares.clear();
    if (vertexs.size() > 0)
        vertexs.clear();
    if (triangles.size() > 0)
        triangles.clear();
}

void Mesh::makeTriangles()
{
    //Aqui creem els triangles
    for (const auto &face : cares) {
        if (face.idxVertices.size() >= 3) {
            vec3 v0 = vec3(vertexs[face.idxVertices[0]]);
            vec3 v1 = vec3(vertexs[face.idxVertices[1]]);
            vec3 v2 = vec3(vertexs[face.idxVertices[2]]);
            
            auto triangle = make_shared<Triangle>(v0, v1, v2);
            //triangle->setMaterial(material);
            triangles.push_back(triangle);
        }
    }
}
glm::vec3 Mesh::getBsCenter() const { 
    return sphere_center;
}
float Mesh::getBsRadius() const { 
    return sphere_radius;
}
bool Mesh::hit(Ray &r, float tmin, float tmax, HitData &info) const
{
    //comprovació primera, si no impacta a la bunding box ja podem descartar
    if (!hitBSphere(r, tmin, tmax)) {
        return false;
    }
    //Aqui utilitzem el hit del triangle per a mesh,
    bool hit_anything = false;
    float closest_t = tmax;

    for (const auto &triangle : triangles) {
        HitData temp_info;
        if (triangle->hit(r, tmin, closest_t, temp_info)) {
            hit_anything = true;
            closest_t = temp_info.t;
            info = temp_info;
            info.mat = material; //Aqui estem assignant el material directaemnt, per no haver d'afegir el material 1 a 1.
        }
    }
    //aquest cas és per, en cas que hi hagi hagu tun impacte, ja calculem les coordenades u v per poder asignar textra
    if (hit_anything) {
        const float pi = glm::pi<float>();
        //Per a aplicar aquest textura, si es mira com 'sha fet en el hit de l'esfera, es veu que es elmateix, el que es veia a les transparències.
        vec3 p = glm::normalize(info.p - sphere_center);
        float theta = acos(glm::clamp(-p.y, -1.0f, 1.0f)); 
        float phi   = atan2(-p.z, p.x) + pi;             
        info.uv     = vec2(phi / (2.0f * pi), theta / pi); 
    }

    return hit_anything;
}

bool Mesh::hitAny(Ray &r, float tmin, float tmax) const
{
    if (!hitBSphere(r, tmin, tmax)) {
        return false;
    }
    for (const auto &triangle : triangles) {
        if (triangle->hitAny(r, tmin, tmax)) {
            return true;
        }
    }
    return false;
}

bool Mesh::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    //escut de l'esfera
    if (!hitBSphere(r, tmin, tmax)) {
        return false;
    }

    bool hit_anything = false;
    size_t start_size = listHitDatas.size(); // Guardem quants elements hi havia abans

    //mirem tots els triangles
    for (const auto &triangle : triangles) {
        if (triangle->allHits(r, tmin, tmax, listHitDatas)) {
            hit_anything = true;
        }
    }

    //posem el material correcte a la Mesh 
    if (hit_anything) {
        for (size_t i = start_size; i < listHitDatas.size(); ++i) {
            listHitDatas[i].mat = material;
        }
    }

    return hit_anything;
}

void Mesh::aplicaTG(shared_ptr<TG> t)
{
}

void Mesh::update(int frame)
{
}

// Funció per eliminar espais al principi i final d'una cadena
void trim(std::string &str)
{
    size_t start = str.find_first_not_of(" \t\r\n");
    size_t end = str.find_last_not_of(" \t\r\n");
    str = (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// Funció per dividir una cadena en parts utilitzant espais com a separador
std::vector<std::string> split(const std::string &str)
{
    std::vector<std::string> tokens;
    std::istringstream stream(str);
    std::string token;
    while (stream >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}



bool Mesh::hitBSphere(Ray &r, float tmin, float tmax) const
{
    //trobem la interseccio
    glm::vec3 oc = r.origin - sphere_center; //vector que va desdel centre de l'esfera fins a l'origen del raig
    float a = glm::dot(r.direction, r.direction);
    float b = 2.0f * glm::dot(oc, r.direction);
    float c = glm::dot(oc, oc) - sphere_radius * sphere_radius; 
    float discriminant = b * b - 4.0f * a * c; 

    //dona negatiu per tant no hi ha contacte amb lesfera 
    if (discriminant < 0) return false;

    float sqrtd = sqrt(discriminant);
    float inv_2a = 1.0f / (2.0f * a);
    float root = (-b - sqrtd) * inv_2a;//calculem la primera arrel
    //comprovem si aquest impacte esta dins del rang de distancies que ens interessa 
    if (root < tmin || root > tmax) {
        root = (-b + sqrtd) * inv_2a;
        if (root < tmin || root > tmax) return false; //no ho esta
    }
    return true;
}

void Mesh::computeBSphere(){
    if (vertexs.empty()){
        sphere_center = glm::vec3(0.0f);
        sphere_radius = 0.0f;
        return;
    }

    // definim uns punts que seran els extrems (quin es el numero mes baix/alt de cada dimensio) per trobar el centre
    glm::vec3 min_v = glm::vec3(vertexs[0]);
    glm::vec3 max_v = glm::vec3(vertexs[0]);

    for (const auto &v : vertexs){
        min_v = glm::min(min_v, glm::vec3(v));
        max_v = glm::max(max_v, glm::vec3(v));
    }

    sphere_center = (min_v + max_v) / 2.0f; //(formula geometrica per trobar el centre)

    // trobem el vertex mes llunya del centre per definir un radi que agafi tot
    for (const auto &v : vertexs){
        float distancia = glm::distance(sphere_center, glm::vec3(v));
        if (distancia > sphere_radius){
            sphere_radius = distancia;
        }
    }

}

// Funció per llegir el fitxer i processar el contingut
void Mesh::load(const std::string &fileName)
{
    std::ifstream file(fileName);
    if (!file)
    {
        std::cerr << "Boundary object file not found.\n";
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        trim(line);
        if (line.empty())
            continue;

        std::vector<std::string> lineParts = split(line);
        if (lineParts.empty())
            continue;

        // Si és un comentari
        if (lineParts[0] == "#")
        {
            // std::cout << "Comment: " << line.substr(1) << std::endl;
        }

        // Si és un vèrtex (v)
        else if (lineParts[0] == "v" && lineParts.size() >= 4)
        {
            vertexs.push_back(glm::vec4(
                std::stof(lineParts[1]),
                std::stof(lineParts[2]),
                std::stof(lineParts[3]),
                1.0f));
        }

        // Si és una normal (vn)
        else if (lineParts[0] == "vn")
        {
            // Placeholder per afegir normals si és necessari
        }

        // Si és una coordenada de textura (vt)
        else if (lineParts[0] == "vt")
        {
            // Placeholder per afegir textures si és necessari
        }

        // Si és una cara (f)
        else if (lineParts[0] == "f" && lineParts.size() >= 4)
        {
            Face face;
            for (size_t i = 1; i <= 3; ++i)
            { // Assumeix triangles
                size_t pos = lineParts[i].find('/');
                int idx = (pos != std::string::npos) ? std::stoi(lineParts[i].substr(0, pos)) - 1 : std::stoi(lineParts[i]) - 1;
                face.idxVertices.push_back(idx);
            }
            cares.push_back(face);
        }
    }

    file.close();
}
