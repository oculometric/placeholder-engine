
# namespace: rtuts; enum UTSTestSeverityCode; classes: RTUTSUnitTestResults, RTUTSNode, RTUTSDataContainer, RTUTSListConstructor, RTUTSTreeConstructor<br>

| library | system | testing | moveable | instantiate |
|---------|--------|---------|----------|-------------|

This system uses a lot of custom made logic in order work. However the domains work due to a stack buff and every time a domain is added a new index is added to the buff and this index also relates to a index in the UTSTree. the node at whos related index as previouselly at the top of the tree gets a child link index added to it and the new node also gets it parent index set to that of the last node index at the top of the stack

ConOutputTestResults renderers/outputs the results and it should work on all platforms apart from play station and UTSTreeConstructor/UTSListConstructor is how you actually put together the test structure.

Tests don't effect the stack as they can not have children but they do still link to there parent node who index will be at the top of the stack. Test functions also require no parameters and a UTSTestSeverityCode return there are no restrictions as to what can go in a test function beyond that. UTSTestSeverityCodes will override lower codeds in parent propagation if they have a higher value.


## Types<br>

| types                                                               | meaning                                                                                                                                                                            |
|---------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| enum RTUTSTestSeverityCode : char                                   | stores the diffrent types of SeverityCodes with TSCPass being the primary code.                                                                                                    |
| class RTUTSUnitTestResults                                          | stores the severity code of the test and also contains a fuction fore writing string to memory that can act as a desription of the isssue or as a file path to where the issue is. |
| typedef UTSNEW_API RTUTSUnitTestResults(*UTSUnitTest)(void* args);  | A format for storing the pointer to unit test functions. the first two arguments can set the code and error description and the last one is how arguments can be recived.          |
| clsss RTUTSNode;                                                    | Contains infomation on tests, child nodes, and parent nodes.                                                                                                                       |
| class RTUTSDataContainer                                            | A format for stoing a collection of UTSNode that can be access as both a vector and a tree.                                                                                        |
| class RTUTSTreeConstructor                                          | Allows you to build and run you unit test and acts a sort of middle man between you and the raw UTSTree.                                                                           |

## Functions<br>

| public RTUTSTreeConstructor class definitions             | what it dose                                                                                                                                     |
|-----------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------|
| void PushDomain(const char* identifyer)                   | Pushs a new domain/child barering node to the tree and then sets it as the active node which all other domain and test pushes will be put under. |
| void PushDomain(std::string type, const char* identifyer) | Pushs a new domain/child barering node to the tree but with a type and a name/holder.                                                            |
| void PopDomain()                                          | Pops the last domain from the setting the pervious active node to the active node once more.                                                     |
| void PushPopTest(const char* identifyer, UnitTest test)   | Pushes a test to a tree and pops it as well because tests cant have children.                                                                    |
| void PushPopNotice(const char* notice)                    | Sends a notices to the console about the nexts test being exacuted bellow.                                                                       |
| void Replant(const char* identifyer = "root")             | Kills the tree and creates another one with a new root which can be given a name.                                                                |
| void RunTests(void* args)                                 | Runs all the unit test with o(n) time thanks to how UTSDataContainer works. arguments can also be passed thougth a args struct into void* args.  |
| RTUTSDataContainer* GetContainer()                        | Gets the constructed tree in a raw/outputable format.                                                                                            |

| public RYUTSListConstructor class definitions             | what it dose                                                                                                                                     |
|-----------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------|
| void AddTest(const char* identifyer, UnitTest test)       | Add a test to the list with a name.                                                                                                              |
| void AddNotice(const char* notice)                        | Sends a notices to the console about the nexts test being exacuted bellow.                                                                       |
| void ClearList()                                          | Kills the list and empties it. tests can then be readded with AddTest.                                                                           |
| void RunTests(void* args)                                 | Runs all the unit test with o(n) time thanks to how UTSDataContainer works. Then it stores the results in the nodes of the tree.                 |
| RTUTSDataContainer* GetContainer()                        | Gets the constructed list in raw/outputable format.                                                                                              |

| public RTUTSDataContainer class definitions          | what it dose                                                                                                                                     |
|------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------|
| void free()                                          | Frees the nodes from the container dose not free the container that shold be do manually using detete.                                           |
| void AddNode(UTSNode node, unsigned int parentIndex) | Adds a node to the container/tree.                                                                                                               |

| public RTUTSDataContainer class definitions          | what it dose                                                                                                                                     |
|------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------|
| void free()                                          | Frees the node and it should not be called if its in a container.                                                                                |

| public RTUTSUnitTestResults class definitions                   | what it dose                                                                                                                                            |
|-----------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------|
| void free()                                                     | Frees the strings assioated with these results                                                                                                          |

| rtuts namespace definitions                                                                                                                                                                               | what it dose                                                                                                                                            |
|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------|
| void ConOutputTestResults(const UTSDataContainer* results, ConOutputSettings settings); ConOutputSettings{bool m_outputRunNotices; bool m_outputFailureDesriptions};                                      | Outputs a UTSDataContainer to console with infomation on what errors occore as long as the tests have been runned.                                      |
| bool ExtOutputTestResults(const UTSDataContainer* results, ExtOutputSettings settings); ExtOutputSettings{bool m_waitForCollection; bool m_projectIsInline};                                              | Outputs a UTSDataContainer to an external file which can then be used by unit test visulizers.                                                          |
| void ConOutputTestSeverityCode(UTSTestSeverityCode testCode);                                                                                                                                             | Not really ment to be used but it outputs a charter with a color related to the code.                                                                   |
| void ConOutputDomainsAndSubDomains(const UTSDataContainer* results, int domainIndex, int depth, ConOutputSettings settings); ConOutputSettings{bool m_outputRunNotices; bool m_outputFailureDesriptions}; | Not really ment to be used but it outputs a small section of the tree to the console.                                                                   |
| void WriteStringSafe(char** writeTo, const char* stringToWrite)                                                                                                                                           | Allows you to write a string to something like the m_testResultDescriptionBuffer, or m_unitTestFileLocationFromRoot without the program going unstable. |

<br>

## Usage examples<br>
### tests example<br>
```
#include <iostream>
#include "lib/RunTimeUnitTestingSystem.h"

rtuts::RTUTSUnitTestResults ExampleTest(void* inArgs)
{
	rtuts::RTUTSUnitTestResults returnData = rtuts::RTUTSUnitTestResults();
	returnData.m_testResultSeverityCode = rtuts::RTUTSUnitTestSeverityCode::TSCPass;

	return returnData;
}

rtuts::RTUTSUnitTestResults ExampleTestB(void* inArgs)
{
	rtuts::RTUTSUnitTestResults returnData = rtuts::RTUTSUnitTestResults();
   returnData.m_testResultSeverityCode = rtuts::RTUTSUnitTestSeverityCode::TSCPass;

   if(TextureControlSystem.HasErrored() == true)
   {
	   returnData.m_testResultSeverityCode = rtuts::RTUTSUnitTestSeverityCode::TSCFail;

	   rtuts::WriteStringInLibrary(&returnData.m_testResultDescriptionBuffer, "TextureControlSystem has failed and HasErrored == true");
	   rtuts::WriteStringInLibrary(&returnData.m_objectFileLocationRelative, "Test\\\\Test.cpp");
	   rtuts::WriteStringInLibrary(&returnData.m_unitTestfileLocationRelative, "Test\\\\Test.cpp");
   }

	return returnData;
}

rtuts::RTUTSUnitTestResults ExampleTestC(void* inArgs)
{
	rtuts::RTUTSUnitTestResults returnData = rtuts::RTUTSUnitTestResults();
	returnData.m_testResultSeverityCode = rtuts::RTUTSUnitTestSeverityCode::TSCPass;

	return returnData;
}

rtuts::RTUTSUnitTestResults ExampleTestD(void* inArgs)
{
	rtuts::RTUTSUnitTestResults returnData = rtuts::RTUTSUnitTestResults();
	returnData.m_testResultSeverityCode = rtuts::RTUTSUnitTestSeverityCode::TSCPass;

	return returnData;
}

```


<br>

### How to render results and use the tree constructor<br>
ConOutputTestResults is how you output/render the results into the console and it requiures you provide it with the constructors container as well as the output settings.

```
int main()
{
	uts::RTUTSTreeConstructor mainTestTree = uts::RTUTSTreeConstructor();

	mainTestTree.PushDomain("namespace", "testing");
	mainTestTree.PushDomain("class", "tester");

	mainTestTree.PushDomain("static");
	mainTestTree.PushTest("ExampleTest", ExampleTest);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PopDomain();

	mainTestTree.PushDomain("instance");
	mainTestTree.PushTest("ExampleTestB", ExampleTestB);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PushTest("ExampleTestC", ExampleTestC);
	mainTestTree.PopDomain();

	mainTestTree.PopDomain();
	mainTestTree.PopDomain();

	mainTestTree.RunTests(nullptr);

	uts::ConOutputTestResults(mainTestTree.GetContainer(), rtuts::ConOutputSettings{true, true});

    std::cout << "Hello World!\n";
}

```

<br>

### This is an example of the exected output.
```
======================================================================================================
Unit Testing System Output
======================================================================================================

[!] root
{
   [!] namespace: testing
   {
      [!] class: tester
      {
         [!] static
         {
            [!] test: ExampleTest
            [+] test: ExampleTestC
            [+] test: ExampleTestC
            [+] test: ExampleTestC
            [+] test: ExampleTestC
         }

         [+] instance
         {
            [+] test: ExampleTestB
            [+] test: ExampleTestD
            [+] test: ExampleTestD
            [+] test: ExampleTestD
            [+] test: ExampleTestD
         }
      }
   }
}

======================================================================================================
```

### An example of how to use domains<br>
Domains are like your unity game objects they can store components/test and they can store other gameobjects/domains but they dont do anything else beyond that and they do not run tests.

Instead tests can be put inside of them and if a test fails it goes red and the domain will go red and so will every other parent domain to the root making it very easy to find out if something went wrong by going to the top of the test output and from there you can scroll down to you find the class and then the sub section and then the test.

Domains can be added with names and they dont need anything else but it is also woth noting for every push domain there MUST be a pop domain and vice versa.

```
	uts::RTUTSTreeConstructor mainTestTree = uts::RTUTSTreeConstructor();

	mainTestTree.PushDomain("namespace", "testing");

	mainTestTree.PushDomain("class", "graphicsA");
	mainTestTree.PushTest("ExampleTestB", ExampleTestB);
	mainTestTree.PopDomain();

	mainTestTree.PushDomain("class", "graphicsB"); //domains can be made with nothing but that is a bit pointless

	mainTestTree.PopDomain();

	mainTestTree.PushDomain("class", "graphicsC");
	mainTestTree.PushTest("ExampleTest", ExampleTest);
	mainTestTree.PopDomain();

	mainTestTree.PushDomain("class", "graphicsD");

	mainTestTree.PopDomain();
	mainTestTree.PopDomain();
```

### How to use the list constructor<br>
The list constructor is pretty much the tree constuctor except without domains or pushes or pops insted its just add and once you undestand this using it is as easy as using the tree constuctor.

```
	uts::RTUTSBindedListConstructor mainTestList = uts::RTUTSBindedListConstructor();

	mainTestList.AddTest("ExampleTest", ExampleTest);
	mainTestList.AddTest("ExampleTestB", ExampleTestB);
	mainTestList.AddNotice("running C block");
	mainTestList.AddTest("ExampleTestC", ExampleTestC);
	mainTestList.AddTest("ExampleTestC", ExampleTestC);
	mainTestList.AddTest("ExampleTestC", ExampleTestC);
	mainTestList.AddTest("ExampleTestC", ExampleTestC);
	mainTestList.AddNotice("running D block");
	mainTestList.AddTest("ExampleTestD", ExampleTestD);
	mainTestList.AddTest("ExampleTestD", ExampleTestD);
	mainTestList.AddTest("ExampleTestD", ExampleTestD);
	mainTestList.AddTest("ExampleTestD", ExampleTestD);
	
	mainTestList.RunTests(nullptr);
	uts::ConOutputTestResults(mainTestList.GetContainer(), true, false);
```

<br>


## Revisions/Updates
| Revision                            | Description                                                                                                                                                                                                                  |
|-------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 1.0.0 created basic testing system  | Created a basic testing system that can render test results, that are in 1 of 2 states, to the console in a tree format.                                                                                                     |
| 2.0.0 converted to dll              | Converted code base to compile for dlls, added print notices for demanding tests. A List constructor version was also added which stores the tests and results soley as a list and I Added more issue states as well.        |
| 3.0.0 add ext output                | Created ext output fuction which can send the results to an external program and I also created an external program which can handle all the unique freature of the results, like the exta issue states.                     |
| 3.0.1 fixed memory issues           | Went over the code base to find memory leaks (just in case there were any) and fixed them and also created write sting in lib which handles certin memory corruption issues that can occour in certain build configurations. |


<br>


## Reflective writings<br>
### Reflection 1.0.0<br>

#### What was developed<br>
The unit test system static library was in whole what was developed this library contains the UTSTreeConstructor which allows you to assemble tests and domains in a way that allows you to easily spot where the failures are in the output in a way that is similer to other unit testing products such as googletest [^3]. The library also contains some helper classes such as UTSTree and UTSNode which acts a tree elments also aiding in this simple to understand view.

Tests can be added though the UTSTree constructor and right now they are only a bool based system with false meaning that a rest failed.

<br>


#### How I feel about this<br>
I really like how this library came together and how well it functions at primary task and I really like how well the UTSTreeConstructor I am not much of a bing fan to the file layout its self as it is a bit different from what I am used to given its a library and all but it is something I can cope with.

<br>


#### Evaluation of work<br>
This library is effective at providing an understandable and readable layout when print the tests and results to console allowing for easy in tracking down issues. It is also effective at running the tests with the time complexity being o(n) as long as the individual tests them self are not factored in to the time complexity.

The library is a static one making it a bit harder to work with and it also means it is still a factor for compile time a non static version can be made but it will require all strings and vectors to be replaced with non likenesses. Likewise there also isn't much detail into the type of error (such as if its a try catch or an error code) and there also isn't information on what tasks its currently processing which is bad because timer related tasks may take a while which will stall execution till there done.

In conclusion the work done so far is sufficient at handling the errors them self's but it lacks the ability to provide a level of comprehensive insight into how exactly a test failed oh what tests are currently being processed.

<br>


#### Conclusion<br>
A lot was learned from this experience prearticular with the std::stacks as well as with asni color code. A lot was also gained from the experience of developing this system but in prearticular the main takeaway is the knowledge I developed in creating my own custom library.

I could of made it so that test functions don't return a simple bool from the start and that would of lead to a better testing and handling of edge cases and I could of made some sort of testing disclaimer for the test that will take a while. but the library as a whole dose function remarkable well without failure or crashing.

<br>


#### Next steps<br>
Next I want to disclaimer support so that tests which can freeze up the program can inform you about it before hand and want to add more error types and maybe turn it into a dll.

<br>


### Reflection 2.0.0<br>
#### What was developed<br>
The library was refactored into a dll which makes it much more portable, modular, memory efficient and faster [^1], and there are now more than two types of issue states as well as notices which can be used to tell you when a test is running that well take a long time. Likwise the UTSListConstructor was also developed for a simple list based view of the issues.

<br>


#### How I feel about this<br>
I really like these improvments and how much clarity they give to the user I dont really like how all the string now have to be const char* [^2] strings but there isnt much I can dow about that.

<br>

#### Evaluation of work<br>
These improvments make the library much more user freindly and provides context to stalls in the testing should they occour but it can be more difficult to use as the strings are now char strings this can however be mitagates with C_str() should it need to be but there is however a maximum length to the string now as well of 1024 so nothing entered into any of the functions can excceced that.


<br>


#### Conclusion<br>
Nothing can be done about the string issue unfounetlly so apart from testing everything, because it all works with pointers, I do not think there is much else to do with this.

<br>


#### Next steps<br>
Test everything and ask for more work.

<br>


### Reflection 3.0.0<br>
#### What was developed<br>
The ablity to export the test resuts out from the program was created and then a program was also created to also recive thoese results was made and this program can also show the unique issue types and take you to the issue locations.

<br>


#### How I feel about this<br>
I really like the export feature and coasponding program because it allows for a more in depth view into the issues and the program can explain things a simple command line can't. but I think I like the buttons that can take you to the source of the issues the most because it makes fixing problems so quick and easy.

<br>

#### Evaluation of work<br>
The new feature means the system is no longer dependent on a console window in order to if eveything is working which is good because of the supported platforms dont have console windows howere the program that was made was made in eltron which dose make it a web app and thoese can slow down the computer but seeing as it isnt an app witch need to continuelesly be open the performance inpact is tolaratable.

<br>


#### Conclusion<br>
These new edition will help with cross platform testing and helps make issue debuing easier at the expense of a CPU proformance inpact when the program is opened which is not severe enougth to warant any action being taken.  

<br>


#### Next steps<br>
Next I will look into finding any memory leaks as I have forgoten to do that and then I will more on to my AI assigments.

<br>


## Relevant sources<br>
   - [How to Write Unit Tests: A Problem-Solving Approach](https://www.testrail.com/blog/how-to-write-unit-tests/)
   - [Unit testing best practices for .NET](https://learn.microsoft.com/en-us/dotnet/core/testing/unit-testing-best-practices)
   - [11 unit testing best practices](https://www.ibm.com/think/insights/unit-testing-best-practices)
   - [Function Pointer in C++](https://www.geeksforgeeks.org/cpp/function-pointer-in-cpp/)
   - [20.1 — Function Pointers](https://www.learncpp.com/cpp-tutorial/function-pointers/)
<br>
   [^1] Microsoft (2024). Dynamic link library (DLL) - Windows Client. [online] learn.microsoft.com. Available at: https://learn.microsoft.com/en-us/troubleshoot/windows-client/setup-upgrade-and-drivers/dynamic-link-library [Accessed 20 Apr. 2026]. <br>
   [^2] TylerMSFT (2025). Linker Tools Error LNK2001. [online] Microsoft.com. Available at: https://learn.microsoft.com/en-us/cpp/error-messages/tool-errors/linker-tools-error-lnk2001?view=msvc-170 [Accessed 20 Apr. 2026]. <br>
   [^3] Google (2020). google/googletest. [online] GitHub. Available at: https://github.com/google/googletest [Accessed 20 Apr. 2026]. <br>
<br>


>library and document done by: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 06/3/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 20/04/2026