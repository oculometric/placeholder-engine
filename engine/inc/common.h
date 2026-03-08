#pragma once
#include <memory>
#include <iostream>
#include <functional>

#define DELETE_COPY_AND_MOVE(name) name (const name & other) = delete;\
    name (name && other) = delete;\
    name & operator=(const name & other) = delete;\
    name & operator=(name && other) = delete

namespace PEngine
{

typedef void* GPUHandle;

}