#pragma once

#include <memory>
#include <vector>

#include <glm/glm.hpp>
#include "Utilities/Image.hpp"

using namespace glm;
using namespace std;

class IntegratorSetup
{
public:
    typedef enum
    {
        ONLINE,
        ANIMATION
    } INTEGRATOR_METHOD;

    typedef enum
    {
        COLOR,
        TEXTURE
    } BACKGROUND_TYPE;

    // Integrator config parameters
    INTEGRATOR_METHOD method;

    bool shadowEnabled; // enable shadows

    int maxDepth;     // maximum depth for recursive ray tracing
    int raysPerPixel; // oversamples

    bool boundingBoxActivated; // enable bounding box acceleration structure

    bool backgroundEnabled; // consider background
    BACKGROUND_TYPE backgroundType;
    shared_ptr<Image> backgroundImage;
    vec3 backgroundColorTop;
    vec3 backgroundColorBottom;

    IntegratorSetup()
    {
        method = ONLINE;

        shadowEnabled = false;

        maxDepth = 1;
        raysPerPixel = 10;

        boundingBoxActivated = false;

        backgroundEnabled = true;
        backgroundType = COLOR;
        backgroundImage = nullptr;
        backgroundColorTop = vec3(0.5f, 0.7f, 1);
        backgroundColorBottom = vec3(1, 1, 1);
    }

    ~IntegratorSetup()
    {
        if (backgroundImage)
            backgroundImage->freeImage();
    }

    IntegratorSetup &operator=(const IntegratorSetup &other)
    {
        if (this != &other)
        { // Evitar autoassignació
            method = other.method;

            shadowEnabled = other.shadowEnabled;

            maxDepth = other.maxDepth;
            raysPerPixel = other.raysPerPixel;
            boundingBoxActivated = other.boundingBoxActivated;

            backgroundEnabled = other.backgroundEnabled;
            backgroundType = other.backgroundType;
            backgroundImage = other.backgroundImage;
            backgroundColorTop = other.backgroundColorTop;
            backgroundColorBottom = other.backgroundColorBottom;
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    }
};
