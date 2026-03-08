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
	std::unordered_map<std::string, DataBlock> m_database;

public:
	DELETE_COPY_AND_MOVE(Filesystem);

	static bool Init();
	static Filesystem* GetInstance();
	static void Destroy();

	static DataBlock Load(const std::string& path);
	static void Store(const std::string& identifier, const DataBlock& data);

	static DataBlock LoadFromDisk(const std::string& path);
	static void StoreToDisk(const std::string& path, const DataBlock& data);

	static void ExportDatabase(const std::string& path);
	static bool ImportDatabase(const std::string& path);

private:
	Filesystem() = default;
	~Filesystem() = default;
};

}
