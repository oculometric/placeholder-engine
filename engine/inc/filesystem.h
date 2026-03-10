#pragma once

#include <common.h>
#include <vector>
#include <string>
#include <unordered_map>
#include <stdint.h>

namespace PEngine
{

typedef std::vector<uint8_t> DataBlock;

/**
 * Singleton class which abstracts file and disk access. Allows management of
 * resource packages, which contain multiple disk resources in one object.
 * 
 * @author Cassette Costen
 */
class Filesystem
{
private:
	// Stores all currently loaded data blocks, against their retrieval identifiers
	std::unordered_map<std::string, DataBlock> m_database;

public:
	DELETE_COPY_AND_MOVE(Filesystem);

	/**
	 * @brief Initialises the Filesystem singleton for static use. Must be called
	 * before the class can be used.
	 * 
	 * @returns `true` if the Filesystem singleton successfully initialised, or
	 * `false` if an error occurred.
	 */
	static bool Init();
	/**
	 * @brief Fetches the singleton instance.
	 * 
	 * @returns Pointer the Filesystem singleton.
	 */
	static Filesystem* GetInstance();
	/**
	 * @brief Deinitialises the singleton. Must be called during engine cleanup.
	 */
	static void Destroy();

	/**
	 * @brief Attempts to fetch the contents of a file or data block. Packed
	 * resources can be accessed by prefixing the path with `res://`.
	 * 
	 * @param path Either the path to the intended file, relative to the directory
	 * containing the executable - such as `resources/textures/image.png` - or 
	 * the identifier of a packed resource - such as `res://textures/image.png`.
	 * @returns If the file/resource is found, returns the contents as an array
	 * of bytes, otherwise returns an empty array.
	 */
	static DataBlock Load(const std::string& path);
	/**
	 * @brief Inserts a named resource into the database. This will not be written
	 * back to disk, unless the database is later exported.
	 * 
	 * @param identifier A name by which the resource can be retrieved later.
	 * Note that if the database already contains an entry with the same identifier,
	 * it will be replaced with the new data. Can be any ASCII string.
	 * @param data The contents of the resource to be stored in the data block, as
	 * an array of bytes.
	 */
	static void Store(const std::string& identifier, const DataBlock& data);

	/**
	 * @brief Reads the entire contents of a specified file from disk.
	 * 
	 * @param path File to read from, relative to the directory containing the
	 * executable.
	 * @returns A byte array containing the contents of the file, or an empty
	 * array if the file could not be found or read.
	 */
	static DataBlock LoadFromDisk(const std::string& path);
	/**
	 * @brief Writes a file to a specified path on disk.
	 * 
	 * @param path File to write to, relative to the directory containing the
	 * executable. If a file with the same name already exists, it will be
	 * silently overwritten.
	 * @param data A byte array which will be written to the file in its
	 * entirety, if the file can be accessed.
	 */
	static void StoreToDisk(const std::string& path, const DataBlock& data);

	/**
	 * @brief Writes all resources currently loaded in the database out to the
	 * specified file path. The `.pack` extension should be used for consistency.
	 * Beware that all currently loaded resources will be exported.
	 * 
	 * @param path File path the database will be written to, relative to the
	 * directory containing the executable.
	 */
	static void ExportDatabase(const std::string& path);
	/**
	 * @brief Loads resources packed into a database stored on disk. All resources
	 * in the package will be loaded; if it contains resources with identifiers
	 * which overlap with already-loaded resources, the already-loaded resources
	 * will be overwritten with the contents of the newly loaded database. Other
	 * already-loaded resources will be preserved.
	 * 
	 * @param path File path to read from, relative to the directory containing the
	 * executable.
	 * @returns `true` if the database file was loaded successfully, or `false` if
	 * an error occurred.
	 */
	static bool ImportDatabase(const std::string& path);

private:
	Filesystem() = default;
	~Filesystem() = default;
};

}
