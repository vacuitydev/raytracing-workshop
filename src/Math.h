#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

/// These are operator overloads from glm. Let's you multiply wacky types with each other.
using glm::operator*;
using glm::operator-;
using glm::operator+;
using glm::operator/;


using glm::vec2;
using glm::vec3;
using glm::vec4;
using glm::normalize;
using glm::dot;

using glm::sqrt;
using glm::clamp;
using glm::value_ptr;