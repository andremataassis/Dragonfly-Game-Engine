Project 2c by Andre Mata Assis

Platform: Windows

All code is engine code with the exception of Tests.h, Tests.cpp, and game.cpp -- that's where main() is. 
In main(), we call a runAllTests() method, located in the Tests files, which prompts the user to pick a test to run in the console.
Going through Tests.cpp will show you what to look for in the log file and in the display, as well as explain how tests work.


How to compile (taken from Prof Claypool's README in the Saucer Shoot tutorial):

0) Setup development environment for Windows. See <http://dragonfly.wpi.edu/engine/index.html#setup> for details.

1) Build, as appropriate for the platform (F7 on Windows from Visual Studio).

2) Run game, as appropriate for the platform (F5 on Windows from Visual Studio)


File directory structure:

creating dragonfly/    contains the code files (cpp, header files) and the log file
	*the log file will be named "dragonfly.log"
	*df-font is the font the game uses

	sounds/		contains sounds tested and a README with credits
	sprites/	contains sprites tested

the Visual Studio sln file should be in the main directory, before you get to the code, where you found this README