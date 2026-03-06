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

	Logger::init();
	Filesystem::init();
	for (size_t i = 2; i < cargs; ++i)
	{
		cout << "storing " << filesystem::relative(vargs[i]).generic_string() << endl;
		Filesystem::store(filesystem::relative(vargs[i]).generic_string(), Filesystem::loadFromDisk(vargs[i]));
	}
	Filesystem::exportDatabase(vargs[1]);

	return 0;
}
