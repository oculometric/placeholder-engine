#pragma once

#include <vector>
#include <string>

namespace PEngine
{

class Filesystem
{
public:
	static std::vector<uint8_t> readFile(std::string path);
};

}
