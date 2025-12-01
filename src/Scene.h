#pragma once
#include <vector>
#include "Sphere.h"
#include "Material.h"
struct Scene{

    std::vector<Sphere> Spheres;
    std::vector<Material> Materials;
};