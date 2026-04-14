#include "Scene.hpp"
#include "Mesh.hpp"
#include "AreaLight.hpp"
Scene::Scene()
{
    camera = make_shared<Camera>();
    globalAmbientLight = vec3(0.1f, 0.1f, 0.1f);
    objects.clear();
    init();
}
void Scene::setBoundingBoxActivated(bool b) { boundingBoxActivated = b; }
bool Scene::hit(Ray &r, float tmin, float tmax, HitData &info) const {
    //Amb aquest nou hit el que estem fent és comprovar la box general que haurem creat per a tots els objectes presents en l'escena actual
    //Amb això comprovem primer el hit de la capsa, ja que fent-ho amb la capsa, ens permet que no haguem d'utilitzra la normal epr a cada esfera.
    HitData box_info;
    //En el cas que no hi hagi anat cap hit doncs fora
    if (boundingBoxActivated && scene_global_box != nullptr) {
        if (!scene_global_box->hit(r, tmin, tmax, box_info)) {
            return false; 
        }
    }

    HitData temp_info;
    bool hit_anything = false;
    float tmax_h = tmax;

    for (const auto& object : objects) {
        if (object->hit(r, tmin, tmax_h, temp_info)) {
            hit_anything = true;
            tmax_h = temp_info.t;
            info = temp_info;
        }
    }
    return hit_anything;
}

bool Scene::hitAny(Ray &r, float tmin, float tmax) const
{
    if (boundingBoxActivated && scene_global_box != nullptr) {
        if (!scene_global_box->hitAny(r, tmin, tmax)) {
            return false; 
        }
    }
    //S'ha implementat la solució proposada pel comentari
    for (const auto& object : objects) {
        if (object->hitAny(r, tmin, tmax)) {
            return true; 
        }
    }
    return false;
}
bool Scene::allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const
{
    bool hit_anything = false;

    //mirem si estem usant la capsa global per optimitzar
    if (this->boundingBoxActivated && scene_global_box != nullptr) {
        HitData box_info;
        if (!scene_global_box->hit(r, tmin, tmax, box_info)) {
            return false;
        }
    }

    //recollim rots els xocs de tots els objectes
    for (const auto& object : objects) {
        if (object->allHits(r, tmin, tmax, listHitDatas)) {
            hit_anything = true;
        }
    }

    //ordenem els xocs per distància 't' (de més a prop a més lluny)
    std::sort(listHitDatas.begin(), listHitDatas.end(), [](const HitData& a, const HitData& b) {
        return a.t < b.t;
    });

    return hit_anything;
}

bool Scene::isInShadow(vec3 point, const shared_ptr<Light> &light) const
{
    // TO DO FITXA 2: Cal implementar aquest metode per a detectar si un punt està en ombra respecte a una llum.
    // Per a això, cal crear un raig que vagi des del punt cap a la llum i comprovar si aquest raig interseca algun objecte de l'escena abans d'arribar a la llum.
    // Si el raig interseca algun objecte, vol dir que el punt està en ombra respecte a aquesta llum, i per tant, cal retornar cert. En cas contrari, cal retornar fals.
    
    //Obtenim la direcció cap a la llum
    vec3 L = light->directionFrom(point);
    float distToLight = light->distanceFrom(point);
    
    //aqui s'està calulcant la sombra, moven l'origne d'ella 
    //Per a evitar acne en la sombra, el que fem és moure una mica l'origen del raig de sombra, 
    //evitant que el raig s'origini dintre l'objecte, cosa que provocaria l'acne.
    vec3 shadowOrigin = point + L * 0.001f; //per evitar el problema de l'acne
    Ray shadowRay(shadowOrigin, L);//Aqui creem el raig de sombra
    
    //I aqui mirem si passa objecte pel mig del raig, on serà que aquell objecte projectara ombra
    if (this->hitAny(shadowRay, 0.001f, distToLight)) {
        return true; 
    }
    return false;
}

void Scene::init()
{
    /*
    Per l'init de l'scene, per a facilitar-nos feina de testing, creem tots els tipus de shaders que tenim, i només caldria canviar 
    la linia on s'esta assignant al mateirual de l'objecte.
    SI és veritat que no és el més optim, però ens permet un tsting rapid, sempre es pot comentar
    En el cas concret de l'init standard només es crea una única esfera, però el seu shading el podem modificar per provar-los tots de manera independent
    sense haver de crear una escena especifica.
    */
    objects.clear();
    objects.push_back(std::make_shared<Sphere>(glm::vec3(0.0f, 0.0f, -5.0f), 1.0f, glm::vec3(1.0f, 0.0f, 0.0f))); // Esfera
    
    //Aqui ja es crea i es seteja el materiual de la esfera
    objects[0]->setMaterial(MaterialFactory::getInstance().createMaterial(glm::vec3(0.2, 0.2, 0.2), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), 10.00, 1.0f, MaterialFactory::LAMBERTIAN));
    //Crear el shader del color pla
    auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::COLOR);
    shader->setDiffuse(objects[0]->getMaterial()->getDiffuse()); //Aqui assignem el color
    //Crea el shader del normalShader
    auto normalShader = ShaderFactory::getInstance().createShader(ShaderFactory::NORMAL);
    //Crea el shader de la sombra
    auto diffuseShader = ShaderFactory::getInstance().createShader(
        objects[0]->getMaterial()->getAmbient(), objects[0]->getMaterial()->getDiffuse(), objects[0]->getMaterial()->getSpecular(), 
        objects[0]->getMaterial()->getShininess(), ShaderFactory::DIFFUSE);
    //El sahder de dibuixos animats1
    auto toonShader = ShaderFactory::getInstance().createShader(
        objects[0]->getMaterial()->getAmbient(), objects[0]->getMaterial()->getDiffuse(), objects[0]->getMaterial()->getSpecular(), 
        objects[0]->getMaterial()->getShininess(), ShaderFactory::TOON);
    
    //Aqui enlloc de diffuseShader fiquem el shader que volguem per obtenir diferentes esferes com es demana a tota la fitxa 1
    objects[0]->getMaterial()->setShader(diffuseShader); 

    computeSceneGlobalBox();//Sempre al final d'aquest mètode hem de cridar al calcuol de la box global, qualsevol canvi amb més o menys objectes
    //farà que s'hagi de modifacr i tornar a crear la box, ja que canvien els objectes que hi han
}

void Scene::generateRandomSpheres(int numSpheres)
{
    //per a generar les esferes o els objectes que es vulguin o com es vulguin

    objects.clear(); //Neteja els objectes anteriors

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> posDist(-5.0f, 5.0f); //Distribució per posició
    std::uniform_real_distribution<float> radDist(0.5f, 1.5f);  //Distribució per radi
    std::uniform_real_distribution<float> colDist(0.0f, 1.0f);  //Distribució per color

    for (int i = 0; i < numSpheres; ++i)
    {
        glm::vec3 center(posDist(gen), posDist(gen), posDist(gen) - 4.0f);
        float radius = radDist(gen);
        glm::vec3 color(colDist(gen), colDist(gen), colDist(gen));

        objects.push_back(std::make_shared<Sphere>(center, radius, color));
        int lastIndex = objects.size() - 1;
        objects[lastIndex]->setMaterial(MaterialFactory::getInstance().createMaterial(color, color, glm::vec3(1.0f), 10.0f, 1.0f, MaterialFactory::LAMBERTIAN));
        auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::DIFFUSE);
        shader->setAmbient(objects[lastIndex]->getMaterial()->getAmbient());
        shader->setDiffuse(objects[lastIndex]->getMaterial()->getDiffuse());
        shader->setSpecular(objects[lastIndex]->getMaterial()->getSpecular());
        shader->setShininess(objects[lastIndex]->getMaterial()->getShininess());
        objects[lastIndex]->getMaterial()->setShader(shader);
    }
    int lastIndex = objects.size() - 1;
    objects[lastIndex]->setMaterial(MaterialFactory::getInstance().createMaterial(glm::vec3(0.2, 0.2, 0.2), glm::vec3(0.8f, 0.8f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), 10.00, 1.0f, MaterialFactory::LAMBERTIAN));
    auto shader = ShaderFactory::getInstance().createShader(ShaderFactory::DIFFUSE);
    shader->setAmbient(objects[lastIndex]->getMaterial()->getAmbient());
    shader->setDiffuse(objects[lastIndex]->getMaterial()->getDiffuse());
    shader->setSpecular(objects[lastIndex]->getMaterial()->getSpecular());
    shader->setShininess(objects[lastIndex]->getMaterial()->getShininess());

    computeSceneGlobalBox(); //De la mateixa manera que ne l'init, si s0augmenten el nombre d'obejctes, estem canviant d'escena, de manera que 
    //hem de tornar a calcaular la box general pre a tots els objetces presents a lescena
}

void Scene::updateLights(const vector<PointLight> &newLights)
{
    lights.clear();
    for (const auto &light : newLights)
    {
        lights.push_back(make_shared<PointLight>(light));
    }
}

vec3 Scene::computeLocalLighting(Ray ray, HitData &info, bool shadowEnabled) const
{
    //ara s'implementa tenint en compte si hi ha sombres o no a més d'implementar per varies llums i sombres
    //Ara això només ho farà per la primera llum
    auto shader = info.mat->getShader();
    if (!shader) {
        return info.mat->getDiffuse(); //Pel cas en que no s'asignés cap shader concret, utilitzariem un color pla
    }

    vec3 finalColor = globalAmbientLight * info.mat->getAmbient();//Enlloc de posar color negre, estem mirant també tot el material proper

    //mirem totes les llums
    for (const auto& light : lights) {
        bool inShadow = false;

        if (shadowEnabled) {
            //aqui movem l'origne de la ombra una mica segons la normal sino tindrem acne
            vec3 shadowOrigin = info.p + info.normal * 0.001f;
            
            if (isInShadow(shadowOrigin, light)) {
                inShadow = true;
            }
        }

        if (!inShadow) {
            //cal poder pasar les coordenades uv pq textureshader les utilitzi
            //son les coords del box hit
            finalColor += shader->computeLocalModel(ray, info.p, info.normal, light, info.uv);
        }
    }

    return finalColor;
    
}
vec3 Scene::computeLocalLightingFactor(Ray ray, HitData &info, bool shadowEnabled) const
{
    auto shader = info.mat->getShader();
    if (!shader) {
        return info.mat->getDiffuse(); 
    }

    //comencem amb la llum ambient global ja que aquesta no fa ombra
    vec3 finalColor = globalAmbientLight * info.mat->getAmbient();

    //mirem totes les llums
    for (const auto& light : lights) {
        float shadowFactor = 1.0f; //per defecte posem 100% de llum

        if (shadowEnabled) {
            //calculem quina fraccio de llum arriba de 0.0 a 1.0
            shadowFactor = computeShadowFactor(info.p, light);
        }
        
        //si arriba una mica de llum calculem el BlinnPhong i el multipliquem per l'ombra
        if (shadowFactor > 0.0f) {
            vec3 localColor = shader->computeLocalModel(ray, info.p, info.normal, light, info.uv);
            finalColor += localColor * shadowFactor; 
        }
    }

    return finalColor;
}

float Scene::computeSingleShadowRay(vec3 point, vec3 L, float distToLight) const 
{
    vec3 shadowOrigin = point + L * 0.001f; 
    Ray shadowRay(shadowOrigin, L);
    vector<HitData> hits;
    
    if (!this->allHits(shadowRay, 0.001f, distToLight, hits)) return 1.0f; 

    

    float shadowFactor = 1.0f;
    for (size_t i = 0; i < hits.size(); ++i) {
        auto transparentMat = dynamic_pointer_cast<Transparent>(hits[i].mat);
        if (transparentMat == nullptr) return 0.0f; 

        if (i + 1 < hits.size()) {
            float d = hits[i+1].t - hits[i].t; 
            float T = std::max(0.0f, 1.0f - (d / transparentMat->getDMax()));
            shadowFactor *= T;
            if (shadowFactor <= 0.001f) return 0.0f; 
            i++; 
        }
    }
    return shadowFactor;
}

void Scene::generateAnimation(int numFrames)
{
    float tx = 0.1f;
    float ty = 0.05f;
    float tz = 0.0f;
    for (auto o : objects)
    {
        glm::vec3 t = glm::vec3(tx, ty, tz);
        auto animation = make_shared<Animation>();
        animation->frameIni = 0;
        animation->frameFinal = numFrames;
        animation->transf = make_shared<TranslateTG>(t);
        o->addAnimation(animation);
    }

}

void Scene::update(int nframe)
{
    for (unsigned int i = 0; i < objects.size(); i++)
    {
        objects[i]->update(nframe);
    }
}

void Scene::aplicaTG(shared_ptr<TG> tg)
{
    //TODO OPCIONAL: aplicar una transformació a tota l'escena, si es desitja
}

void Scene::computeSceneGlobalBox(){
    if(objects.empty()){
        //Aquest cas és perquè la caixa global s'ha de fer tenint en compte els objectes que hi ha a l'escena 
        //d'aquesta manera en el cas que no hi hagi cap objecte a l'escena, no caldrà pas fer cap box
        scene_global_box = nullptr;
        return;
    }

    glm::vec3 global_min(std::numeric_limits<float>::max());
    glm::vec3 global_max(std::numeric_limits<float>::lowest());

    //Si s'arriba aqui ja sabem que minm 1 objecte està a l'escena, per taant procedim al calcul de la box
    for (const auto& obj : objects) {
        glm::vec3 obj_minim, obj_maxim;
        bool has_bounding_box = false;
        
        // Comprovem si l'objecte és una esfera 
        if (auto sphere = dynamic_pointer_cast<Sphere>(obj)) {
            
            sphere->computeboundingBox(obj_minim, obj_maxim);
            //Com veiem aqui el que estem fent és, per a tots els elements dins l'array d'objectes, en el cas que siguin 
            //esfera, utilitzarem el seu metode que calcula la caixa de hit pel seu objecte, de manera que obtindrem valor amin i max tenint en compte 
            //el que ens retorna le mètode de l'esfera
            has_bounding_box = true;

        }//Comprovem si l'objecte és una caixa
        else if (auto box = dynamic_pointer_cast<Box>(obj)) {
            
            obj_minim = box->getMin();
            obj_maxim = box->getMax();
            has_bounding_box = true;
        }
        //Comprovem si l'objecte és una malla
        else if (auto mesh = dynamic_pointer_cast<Mesh>(obj)) {
            
            glm::vec3 centre = mesh->getBsCenter();
            float radi = mesh->getBsRadius();
            
            obj_minim = centre - glm::vec3(radi);
            obj_maxim = centre + glm::vec3(radi);
            has_bounding_box = true;
        }
        //Comprovem si l'obkecte és un triangle
        else if (auto triangle = dynamic_pointer_cast<Triangle>(obj)) {
            triangle->computeboundingBox(obj_minim, obj_maxim);
            has_bounding_box = true;
        }

        // Si hem pogut agafar els limits comprovem si cal actualitzar el global
        if (has_bounding_box) {
            global_min = glm::min(global_min, obj_minim);
            global_max = glm::max(global_max, obj_maxim);
        }
    }
    scene_global_box = make_shared<Box>(global_min, global_max);
}
