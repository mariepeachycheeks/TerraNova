all: bin/game bin/SDL2jeu

bin:
	mkdir -p bin

obj:
	mkdir -p obj

bin/game: obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/main.o
	g++ -ggdb obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/main.o -o bin/game

obj/main.o: src/main.cpp src/Personage.h src/Terrain.h src/Game.h
	g++ -ggdb -c src/main.cpp -o obj/main.o


bin/SDL2jeu: obj/JeuSDL.o obj/SDLJeu.o obj/SDLSprite.o obj/Terrain.o obj/Personage.o obj/Terrain.o
	g++ -ggdb obj/JeuSDL.o obj/SDLJeu.o obj/SDLSprite.o obj/Terrain.o obj/Personage.o obj/Terrain.o -o bin/SDL2jeu $(sdl2-config --libs) -I/src/SDL2/include/SDL2 -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

obj/SDLJeu.o : src/SDL2/SDLJeu.cpp src/SDL2/JeuSDL.cpp
	g++ -ggdb -Wall -c src/SDL2/SDLJeu.cpp -o obj/SDLJeu.o

obj/JeuSDL.o : src/SDL2/JeuSDL.cpp src/SDL2/SDLSprite.h src/Terrain.h src/Personage.h src/Case.h
	g++ -ggdb -Wall -c src/SDL2/JeuSDL.cpp -o obj/JeuSDL.o

obj/SDLSprite.o : src/SDL2/SDLSprite.cpp src/SDL2/SDLSprite.h
	g++ -ggdb -Wall -c src/SDL2/SDLSprite.cpp -o obj/SDLSprite.o

obj/Game.o: src/Game.cpp src/Game.h src/Personage.h src/Terrain.h 
	g++ -ggdb -c src/Game.cpp -o obj/Game.o

obj/Personage.o: src/Personage.cpp src/Personage.h
	g++ -ggdb -c src/Personage.cpp -o obj/Personage.o

obj/Terrain.o: src/Terrain.cpp src/Terrain.h src/Case.h 
	g++ -ggdb -c src/Terrain.cpp -o obj/Terrain.o 

obj/Case.o: src/Case.cpp src/Case.h
	g++ -ggdb -c src/Case.cpp -o obj/Case.o
	
clean:
	rm -f obj/*.o bin/game bin/SDL2jeu
