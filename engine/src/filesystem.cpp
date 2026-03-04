#include <filesystem.h>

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
		cout << "unable to open file " << path << endl;
		return { };
	}

	vector<uint8_t> data;
	data.resize(file.tellg());
	file.seekg(ios::beg);
	file.read(reinterpret_cast<char*>(data.data()), data.size());

	return data;
}
