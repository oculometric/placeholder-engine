#include <filesystem.h>

#include <logger.h>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <cstring>

using namespace PEngine;
using namespace std;

static Filesystem* s_instance;

bool Filesystem::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Filesystem Failed To Init");
		return false;
	}

	LOG_SUCCESS("Filesystem Init Success");
	return true;
}

Filesystem* Filesystem::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Filesystem();
	}

	return s_instance;
}

void Filesystem::Destroy()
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

DataBlock Filesystem::Load(const string& path)
{
	if (path.starts_with("res://"))
	{
		auto it = s_instance->m_database.find(path.substr(6));
		if (it == s_instance->m_database.end())
		{
			LOG_ERROR("unable to open file: " + path);
			return { };
		}
		return it->second;
	}
	else
		return LoadFromDisk(path);
}

void Filesystem::Store(const string& identifier, const DataBlock& data)
{
	s_instance->m_database[identifier] = data;
}

DataBlock Filesystem::LoadFromDisk(const string& path)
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

void Filesystem::StoreToDisk(const string& path, const DataBlock& data)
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
	uint32_t m_signature = 0xCA55E77E;
	uint32_t m_numBlocks = 0;
	uint32_t m_fileSize = 0;
};

struct BlockHeader
{
	uint32_t m_identSize = 0;
	uint32_t m_dataSize = 0;
};

void Filesystem::ExportDatabase(const string& path)
{
	PackageHeader header;
	header.m_numBlocks = static_cast<uint32_t>(s_instance->m_database.size());
	header.m_fileSize = sizeof(PackageHeader);

	for (const auto& pair : s_instance->m_database)
		header.m_fileSize += sizeof(BlockHeader) + static_cast<uint32_t>(pair.first.size()) + static_cast<uint32_t>(pair.second.size());

	DataBlock databaseBlock(header.m_fileSize);
	size_t offset = 0;
	memcpy(databaseBlock.data(), &header, sizeof(PackageHeader));
	offset += sizeof(PackageHeader);

	for (const auto& pair : s_instance->m_database)
	{
		BlockHeader block;
		block.m_identSize = static_cast<uint32_t>(pair.first.size());
		block.m_dataSize = static_cast<uint32_t>(pair.second.size());
		memcpy(databaseBlock.data() + offset, &block, sizeof(BlockHeader));
		offset += sizeof(BlockHeader);
		memcpy(databaseBlock.data() + offset, pair.first.data(), pair.first.size());
		offset += pair.first.size();
		memcpy(databaseBlock.data() + offset, pair.second.data(), pair.second.size());
		offset += pair.second.size();
	}

	StoreToDisk(path, databaseBlock);
}

bool Filesystem::ImportDatabase(const string& path)
{
	DataBlock databaseBlock = LoadFromDisk(path);
	if (databaseBlock.empty())
	{
		LOG_ERROR("package database '" + path + "' appears to be empty!");
		return false;

	}

	if (databaseBlock.size() < sizeof(PackageHeader))
	{
		LOG_ERROR("package database '" + path + "' appears to be truncated!");
		return false;
	}

	PackageHeader header;
	memcpy(&header, databaseBlock.data(), sizeof(PackageHeader));

	if (header.m_signature != 0xCA55E77E)
	{
		LOG_ERROR("package database '" + path + "' has an invalid signature!");
		return false;
	}

	if (databaseBlock.size() != header.m_fileSize)
	{
		LOG_ERROR("package database '" + path + "' has an invalid file size!");
		return false;
	}

	uint8_t* start_ptr = databaseBlock.data() + sizeof(header);
	const uint8_t* end_ptr = databaseBlock.data() + header.m_fileSize;

	for (size_t b = 0; b < header.m_numBlocks; ++b)
	{
		if (start_ptr + sizeof(BlockHeader) > end_ptr)
		{
			LOG_ERROR("package database '" + path + "' is corrupted!");
			return false;
		}
		BlockHeader block;
		memcpy(&block, start_ptr, sizeof(BlockHeader));
		if (start_ptr + sizeof(BlockHeader) + block.m_dataSize + block.m_identSize > end_ptr)
		{
			LOG_ERROR("package database '" + path + "' is corrupted!");
			return false;
		}
		start_ptr += sizeof(BlockHeader);
		string identifier(block.m_identSize, ' ');
		memcpy(identifier.data(), start_ptr, block.m_identSize);
		start_ptr += block.m_identSize;
		DataBlock data(block.m_dataSize);
		memcpy(data.data(), start_ptr, block.m_dataSize);
		start_ptr += block.m_dataSize;

		Store(identifier, data);
	}
	LOG_SUCCESS("Database: " + path + " Imported!");
	return true;
}
