#!/bin/bash 

g++ -Wall -O2 -c Player.cpp Scene.cpp -I/home/frank/Documents/SFML-3.1.0/include && g++ Player.o Scene.o -o Player -L/home/frank/Documents/SFML-3.1.0/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system && export LD_LIBRARY_PATH=/home/frank/Documents/SFML-3.1.0/lib && ./Player $1
