#include <filesystem.h>

#include <logger.h>
#include <fstream>
#include <iostream>

using namespace PEngine;
using namespace std;

vector<uint8_t> Filesystem::readFile(string path)
{
	ifstream file;
	file.open(path, ios::binary | ios::ate);
	if (!file.is_open())
	{
		Logger::logMessage(Logger::MEDIUM_ERROR, "unable to open file: " + path);
		return { };
	}

	vector<uint8_t> data;
	data.resize(file.tellg());
	file.seekg(ios::beg);
	file.read(reinterpret_cast<char*>(data.data()), data.size());

	return data;
}
