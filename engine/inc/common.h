#pragma once
#include <memory>
#include <iostream>
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>

// Macro used for deleting copy/move constructors/operators. Should be
// applied in all classes which are intended to be handled exclusively
// as pointers. Replace 'name' with the name of your class
#define DELETE_COPY_AND_MOVE(name) name (const name & other) = delete;\
    name (name && other) = delete;\
    name & operator=(const name & other) = delete;\
    name & operator=(name && other) = delete

namespace PEngine
{

// Generic handle type to anonymise API-specific resource handles
// in header files
typedef void* GPUHandle;

}