#include <filesystem.h>
#include <logger.h>
#include <iostream>
#include <filesystem>

using namespace PEngine;
using namespace std;

int main(const unsigned int cargs, const char** vargs)
{
	if (cargs < 2)
		return 1;

	Logger::Init();
	Filesystem::Init();
	for (size_t i = 2; i < cargs; ++i)
	{
		cout << "storing " << filesystem::relative(vargs[i]).generic_string() << endl;
		Filesystem::Store(filesystem::relative(vargs[i]).generic_string(), Filesystem::LoadFromDisk(vargs[i]));
	}
	Filesystem::ExportDatabase(vargs[1]);

	return 0;
}
