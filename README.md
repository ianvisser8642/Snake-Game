# Snake-Game
First in my series of games that I am building from scratch with  no game engine

Coded in C++ this is a single file game where I use the win32 API to create a window and draw on it

Commands to generate new exe files after changes to main.cpp:
cd src //correct directory
g++ main.cpp -o snakeGame.exe -luser32 -lgdi32 //build exe file
.\snakeGame.exe //run exe file

g++ --version:                             
g++.exe (Rev3, Built by MSYS2 project) 14.1.0
Copyright (C) 2024 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

Coded in VS Code
