# Standards \& Program Practices

## Code

### \- Language \& Swearing

We are constructing this program for others to use, therefore all language must be pertinent, professional and consistent.
**This means that no swearing should be used at all, including comments.**
In the scenario where our program is given to others or even potentially sold, unprofessionalism like this can be extremely detrimental to reputation, therefore it is best avoided entirely.

### \- Google C++ Style Guide

To standardize our code to an industry level style guide we will be using the Google style guide as a base.
This is for cohesive functionality \& legibility.

**https://google.github.io/styleguide/cppguide.html**



### \- Naming Conventions

This will be a reference guide for all naming conventions used throughout the project.
These were agreed upon by all team members in week 1, any additions are more than fine but should be relayed to the Team Lead to then be distributed among team members.

* file\_names -> snake\_case

  * Filenames should be all lowercase and include underscores to separate words
* TypeNames (Classes, Structs, Functions, ENums, Namespace etc) -> PascalCase

  * Type names start with a capital letter and have a capital letter for each new word, with no underscores
* variableNames -> camelCase

  * Variable names start with a lower case letter for the first word and have a capital letter for each new word, no underscores

    * k\_constantVar
    * m\_memberVar
    * t\_textureVar

### \- Code Style

Here you will find specifically implemented rules for further consistent code legibility.
These do not follow a guide, but instead are rules agreed upon in team meetings. Any additions must be raised and approved in said meetings or the coding-standards chat.

**Namespace indentation**
*All code within namespaces must not be indented*
As we will be using namespaces extensively, having code contained within namespaces indented will create unecessary white space.

### \- Comments

**DOXYGEN Comments**

The DOXYGEN comment format will be used in order to easily standardize our comment style and syntax.
Team members already have experience with it and the standardized template makes for easy referencing.
It also has markdown functionality, so helps with integrating if necessary.

**https://www.doxygen.nl/manual/docblocks.html**

## Github Commits

When committing work to Github, ensure a clear and concise commit title. This title should be limited to *at maximum 3/4 words.*
Specifics can then be defined in the more verbose details attached to the commit.

This is ensure that if members want to go back through commits to check on anything they can easily understand each commit by glance.
Then if further details are needed they can check commit details.

## Documentation

All our documentation will be using Github Flavoured Markdown.
**https://github.github.com/gfm/**

Will also include a standard markdown cheat sheet for quick reference
**https://www.markdownguide.org/cheat-sheet/**

Documentation will be named in capitals and limited to one/two words based on the topic it is documenting.

Keep all documentation in the docs folder. If you need to, create sub-folders for more complex documentation.

