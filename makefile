Make:
	g++ -Wall -O2 -c Main.cpp Scene.cpp -I/home/frank/Documents/SFML-3.1.0/include && g++ Main.o Scene.o -o BallGame -L/home/frank/Documents/SFML-3.1.0/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system && export LD_LIBRARY_PATH=/home/frank/Documents/SFML-3.1.0/lib && ./BallGame
