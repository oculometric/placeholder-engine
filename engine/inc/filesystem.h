#pragma once

#include <common.h>
#include <vector>
#include <string>
#include <unordered_map>

namespace PEngine
{

typedef std::vector<uint8_t> DataBlock;

class Filesystem
{
private:
	std::unordered_map<std::string, DataBlock> database;

public:
	DELETE_COPY_AND_MOVE(Filesystem);

	static bool init();
	static Filesystem* getInstance();
	static void destroy();

	static DataBlock load(const std::string& path);
	static void store(const std::string& identifier, const DataBlock& data);

	static DataBlock loadFromDisk(const std::string& path);
	static void storeToDisk(const std::string& path, const DataBlock& data);

	static void exportDatabase(const std::string& path);
	static bool importDatabase(const std::string& path);

private:
	Filesystem() = default;
	~Filesystem() = default;
};

}
