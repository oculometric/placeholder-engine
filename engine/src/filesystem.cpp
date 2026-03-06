#include <filesystem.h>

#include <logger.h>
#include <fstream>
#include <iostream>
#include <filesystem>

using namespace PEngine;
using namespace std;

static Filesystem* s_instance;

bool Filesystem::init()
{

	if (getInstance() == nullptr)
	{
		LOG_CRITICAL("Filesystem Failed To Init");
		return false;
	}

	LOG_SUCCESS("Filesystem Init Success");
	return true;
}

Filesystem* Filesystem::getInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Filesystem();
	}

	return s_instance;
}

void Filesystem::destroy()
{
	if (s_instance)
	{
		delete s_instance;
		s_instance = nullptr;
	}
	else
	{
		LOG_WARNING("Filesystem has already been shutdown! Did you mean to call destroy?");

	}
}

DataBlock Filesystem::load(const string& path)
{
	if (path.starts_with("res://"))
	{
		auto it = s_instance->database.find(path.substr(6));
		if (it == s_instance->database.end())
		{
			LOG_ERROR("unable to open file: " + path);
			return { };
		}
		return it->second;
	}
	else
		return loadFromDisk(path);
}

void Filesystem::store(const string& identifier, const DataBlock& data)
{
	s_instance->database[identifier] = data;
}

DataBlock Filesystem::loadFromDisk(const string& path)
{
	ifstream file;
	file.open(path, ios::binary | ios::ate);
	if (!file.is_open())
	{
		LOG_ERROR("unable to open file: " + path);
		return { };
	}

	vector<uint8_t> data;
	data.resize(file.tellg());
	file.seekg(ios::beg);
	file.read(reinterpret_cast<char*>(data.data()), data.size());

	return data;
}

void Filesystem::storeToDisk(const string& path, const DataBlock& data)
{
	ofstream file;
	try
	{
		filesystem::create_directories(filesystem::path(path).remove_filename());
	} catch (std::exception e) { }
	file.open(path, ios::binary);
	if (!file.is_open())
	{
		LOG_ERROR("unable to store file: " + path);
		return;
	}

	file.write(reinterpret_cast<const char*>(data.data()), data.size());
}

struct PackageHeader
{
	uint32_t signature = 0xCA55E77E;
	uint32_t num_blocks = 0;
	uint32_t file_size = 0;
};

struct BlockHeader
{
	uint32_t ident_size = 0;
	uint32_t data_size = 0;
};

void Filesystem::exportDatabase(const string& path)
{
	PackageHeader header;
	header.num_blocks = static_cast<uint32_t>(s_instance->database.size());
	header.file_size = sizeof(PackageHeader);

	for (const auto& pair : s_instance->database)
		header.file_size += sizeof(BlockHeader) + static_cast<uint32_t>(pair.first.size()) + static_cast<uint32_t>(pair.second.size());

	DataBlock database_block(header.file_size);
	size_t offset = 0;
	memcpy(database_block.data(), &header, sizeof(PackageHeader));
	offset += sizeof(PackageHeader);

	for (const auto& pair : s_instance->database)
	{
		BlockHeader block;
		block.ident_size = static_cast<uint32_t>(pair.first.size());
		block.data_size = static_cast<uint32_t>(pair.second.size());
		memcpy(database_block.data() + offset, &block, sizeof(BlockHeader));
		offset += sizeof(BlockHeader);
		memcpy(database_block.data() + offset, pair.first.data(), pair.first.size());
		offset += pair.first.size();
		memcpy(database_block.data() + offset, pair.second.data(), pair.second.size());
		offset += pair.second.size();
	}

	storeToDisk(path, database_block);
}

bool Filesystem::importDatabase(const string& path)
{
	DataBlock database_block = loadFromDisk(path);
	if (database_block.empty())
	{
		LOG_ERROR("package database '" + path + "' appears to be empty!");
		return false;

	}

	if (database_block.size() < sizeof(PackageHeader))
	{
		LOG_ERROR("package database '" + path + "' appears to be truncated!");
		return false;
	}

	PackageHeader header;
	memcpy(&header, database_block.data(), sizeof(PackageHeader));

	if (header.signature != 0xCA55E77E)
	{
		LOG_ERROR("package database '" + path + "' has an invalid signature!");
		return false;
	}

	if (database_block.size() != header.file_size)
	{
		LOG_ERROR("package database '" + path + "' has an invalid file size!");
		return false;
	}

	uint8_t* start_ptr = database_block.data() + sizeof(header);
	const uint8_t* end_ptr = database_block.data() + header.file_size;

	for (size_t b = 0; b < header.num_blocks; ++b)
	{
		if (start_ptr + sizeof(BlockHeader) > end_ptr)
		{
			LOG_ERROR("package database '" + path + "' is corrupted!");
			return false;
		}
		BlockHeader block;
		memcpy(&block, start_ptr, sizeof(BlockHeader));
		if (start_ptr + sizeof(BlockHeader) + block.data_size + block.ident_size > end_ptr)
		{
			LOG_ERROR("package database '" + path + "' is corrupted!");
			return false;
		}
		start_ptr += sizeof(BlockHeader);
		string identifier(block.ident_size, ' ');
		memcpy(identifier.data(), start_ptr, block.ident_size);
		start_ptr += block.ident_size;
		DataBlock data(block.data_size);
		memcpy(data.data(), start_ptr, block.data_size);
		start_ptr += block.data_size;

		store(identifier, data);
	}
	LOG_SUCCESS("Database: " + path + " Imported!");
	return true;
}
