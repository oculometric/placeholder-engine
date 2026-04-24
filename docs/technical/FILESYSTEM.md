<style>
    t { color: #fab52f }
    k { font-weight: inherit; color: #fb4a37 }
    f { color: #91b32a }
</style>

# <k>namespace</k>: <t>PEngine</t>; <k>classes</k>: <t>Filesystem</t>

## Overview

The graphics module provides an abstracted interface onto the filesystem. It also provides the capability to package many asset files into a single binary database, import/export those databases, and load/store assets from currently loaded databases. This is performed via the use of file paths expressed relative to the `res` directory of the current project, and prefixed with `res://`. Files under that path will (if the build system is set up correctly) be collected by the `packager.exe` tool into a suitably named package file which must be loaded by the developer when starting their application - for example, the Jetball(TM) project loads `jetball.pack` immediately on startup, and then resources for the game are then accessed in a form such as `res://fiat.obj`.

The `Filesystem` class is a singleton/static class, and the `Init` and `Destroy` functions should not be used by the end developer; they are called by the engine during initialisation.

## Types

|Types|Meaning|
|-|-|
|<k>typedef</k> <t>DataBlock</t>|Represents a byte array/block of binary data|
|<k>class</k> <t>Filesystem</t>|Abstracts file and disk access, and allows management of resource packages|

## Functions

#### Public

|<k>class</k> <t>Filesystem</t> |Job|
|-|-|
|<k>static</k> <t>bool</t> <f>Init</f>()|Initialises the Filesystem singleton for static use. Called internally by the engine|
|<k>static</k> <t>Filesystem</t>* <f>GetInstance</f>()|Fetches the singleton instance|
|<k>static</k> <k>void</k> <f>Destroy</f>()|Deinitialises the singleton. Called internally by the engine|
|<k>static</k> <t>DataBlock</t> <f>Load</f>(<k>const</k> std::<t>string</t>& path)|Attempts to fetch the contents of a file or data block|
|<k>static</k> <t>void</t> <f>Store</f>(<k>const</k> std::<t>string</t>& identifier, <k>const</k> <t>DataBlock</t>& data)|Inserts a named resource into the database|
|<k>static</k> <t>DataBlock</t> <f>LoadFromDisk</f>(<k>const</k> std::<t>string</t>& path)|Reads the entire contents of a specified file from disk|
|<k>static</k> <t>void</t> <f>StoreToDisk</f>(<k>const</k> std::<t>string</t>& path, <k>const</k> <t>DataBlock</t>& data)|Writes a file to a specified path on disk|
|<k>static</k> <t>void</t> <f>ExportDatabase</f>(<k>const</k> std::<t>string</t>& path)|Writes all resources currently loaded in the database out to the specified file path|
|<k>static</k> <t>bool</t> <f>ImportDatabase</f>(<k>const</k> std::<t>string</t>& path)|Loads resources packed into a database stored on disk. All resources in the package will be loaded, overwriting existing resources with duplicate identifiers|

#### Private

|<k>class</k> <t>Filesystem</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>Filesystem</f>()||

## Revisions/Updates

|Date|Rev|Description % Rationale|
|-|-|-|
|04/03/26|Base|Basic file reading abstraction|
|05/03/26|Rev 1|Implemented package management capability including package file export/import|
|06/03/26|Rev 2|Refactored function/member names for standards compliance|

## Reflective Writings

Adding package management capabilities in Rev 1 made it much easier to handle game resources. Game resources can be passed around as a single `.pack` file. Engine resources are stored in an `engine.pack` file. This makes distribution of finished projects quite easy. Additionally, the fact that loaded resources with the same name will overwrite existing ones makes it quite easy for modders to modify existing game resources. If they can cause their own `.pack` file to be loaded after the game's base resources, and the former contains a modified "splash_screen.png", then the game's "splash_screen.png" will be ignored, making modding easy without having to modify base game resources. It also allows strategic developers to split their assets across multiple `.pack` files if a particular platform has issues with single file size limitations.

The key limitation of the package manager as it exists is that all assets from a package have to be loaded into CPU memory at once, and kept there, potentially meaning huge (or more often unachievable) memory usage. A very beneficial overhaul of the internal mechanism of the `Filesystem` class would be to load only the resource index from `Import`ed packages, and use that to load resources out of the package from disk as needed by the application (thus preserving current developer-facing behaviour). However, this would introduce latency when loading large assets during scene changes, so it would likely be beneficial for the developer to be able to mark a resource as 'wanting preload' (necessitating an extra function on the `Filesystem` class), so that it can be loaded from disk asynchronously, and then transformed into an actual loaded asset when it becomes needed (e.g. a texture, mesh, or shader) without waiting for the disk. This would also allow more effective pruning of unneeded resource data from memory.

Revisions could also be made to improve the integrity and richness of the package file format. There is minimal metadata about each resource within it; new metadata could be added such as the original path it was loaded from, the modification date on the original file, the author, and so on. In addition, checksums could be added to the package header and block headers (see below) and canaries could be added around their respective payloads to verify unintended changes are not made to the file. Additionally, the file could be restructured to move the block headers into a single table at the start of the file (akin to an index), where their identifiers and data are specified with offsets as well as sizes. This would facilitate resolving the limitation mentioned above, in addition to making the file format potentially more compressible using ZIP. Further, it would allow the introduction of padding and alignment of data blocks, potentially accelerating decoding.

## Diagrams

The following diagram demonstrates how package files are formatted on disk. Numbers represent byte indices. Each file contains exactly one _package header_, consisting of signature, block count, and total file size. This is immediately followed by a number of _blocks_. A _block_ begins with a _block header_, consisting of the identifier size and the data size, and is then followed by its _identifier_ as a byte stream, then its _data_ also as a byte stream.

The size of the file must match the size shown in the _package header_, and the number of _blocks_ which are read is defined by the block count. Within each _block_, the size of the _identifier_ (i.e. the name of the resource) is defined by the identifier size in the _block header_, and likewise for the _data_.

In the example below, the block count is 2. Within the first _block_, the identifier size would have the value 12, and the data size would have the value 16. The total file size would be 80.
```mermaid
---
title: "Example Package File"
config: {
  "theme": "dark",
  "packet": {
    "bitsPerRow": 16,
    "bitWidth": 48
  }
}
---
packet
0-3: "Package Header: Signature"
4-7: "Package Header: Block Count"
8-11: "Package Header: Total File Size"

12-15: "Block 1 Header: ID Size"
16-19: "Block 1 Header: Data Size"
20-31: "Block 1 ID (variable, defined by ID Size)"
32-47: "Block 1 Data (variable, defined by Data Size)"

48-51: "Block 2 Header: ID Size"
52-55: "Block 2 Header: Data Size"
56-63: "Block 2 ID (variable, defined by ID Size)"
64-79: "Block 2 Data (variable, defined by Data Size)"
```

## Relevant Sources

I experimented with a system like this initially with a personal project[^1] which provided me with a foundation that was iterated on to produce the current implementation.

I also considered the ELF executable file format when coming up with the package file format, with respect to its 'file' header, followed by many 'section' headers (although my implementation is much simpler). A digestible reference for the ELF format can be found here[^2].

[^1]: Costen, C. (2026). hop-engine. [Software].
[^2]: (https://wiki.osdev.org/ELF_Tutorial)[https://wiki.osdev.org/ELF_Tutorial]

>Section Owner: Cassette Costen, [c025180n@student.staffs.ac.uk](mailto:c025180n@student.staffs.ac.uk) | First Created: 24/04/26 Last Updated: 24/04/26.