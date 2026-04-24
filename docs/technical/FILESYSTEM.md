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

All updates, revisions and bug fixes to component go here

|Revision|Description % Rationale|
|-|-|
|\[Date] Example Revision Title|Outline changes \& explain|

## Reflective Writings

Add more verbose reasoning and reflection if scope exceeds Revisions/Updates section

## Diagram Examples

70%+ asks for diagrams for less obvious code portions.
Here is an example of one you may use within markdown text.

```mermaid
graph TD;
    A-->B;
    A-->C;
    B-->D;
    C-->D;
```

## Relevant Sources

List of sources/materials used.

Citation inserts should be using GFM footnotes like this [^1]

https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax#footnotes

https://github.blog/changelog/2021-09-30-footnotes-now-supported-in-markdown-fields/

Add the list of sources below then use footnotes to add citations to your documentation.

[^1]: Battistella,K. (2026). Incredible Footnote Example. Staffordshire:StaffsUni

>Section Owner: Cassette Costen, [c025180n@student.staffs.ac.uk](mailto:c025180n@student.staffs.ac.uk) | First Created: 24/04/26 Last Updated: 24/04/26.