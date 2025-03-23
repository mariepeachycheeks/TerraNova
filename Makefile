CXXFLAGS = -I ./src/SDL2/include 
LDFLAGS = -L ./src/SDL2/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer 

all: bin/game bin/SDL2jeu

bin:
	mkdir -p bin

obj:
	mkdir -p obj

bin/game: obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/main.o obj/Maison.o
	g++ -ggdb -g obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/Maison.o obj/main.o -o bin/game

bin/SDL2jeu: obj/SDLSprite.o obj/SDLEvent.o obj/Terrain.o obj/Personage.o obj/Case.o obj/SDLJeu.o obj/JeuSDL.o obj/Maison.o
	g++ -ggdb -g obj/Terrain.o obj/SDLEvent.o obj/Personage.o obj/Case.o obj/SDLSprite.o obj/SDLJeu.o obj/JeuSDL.o obj/Maison.o -o bin/SDL2jeu $(CXXFLAGS) $(LDFLAGS)

obj/main.o: src/main.cpp src/Personage.h src/Terrain.h src/Game.h
	g++ -ggdb -g -c src/main.cpp -o obj/main.o

obj/Personage.o: src/Personage.cpp src/Personage.h
	g++ -ggdb -g -c src/Personage.cpp -o obj/Personage.o 

obj/Terrain.o: src/Terrain.cpp src/Terrain.h src/Case.h
	g++ -ggdb -g -c src/Terrain.cpp -o obj/Terrain.o 

obj/Case.o: src/Case.cpp src/Case.h
	g++ -ggdb -g -c src/Case.cpp -o obj/Case.o 

obj/SDLJeu.o: src/SDL2/SDLJeu.cpp src/SDL2/SDLSprite.h src/SDL2/SDLJeu.h src/Personage.h src/Terrain.h src/Case.h
	g++ -ggdb -Wall -g -c src/SDL2/SDLJeu.cpp -o obj/SDLJeu.o -I ./src/SDL2/include

obj/JeuSDL.o: src/SDL2/JeuSDL.cpp src/SDL2/SDLJeu.h src/SDL2/SDLEvent.h
	g++ -ggdb -Wall -g -c src/SDL2/JeuSDL.cpp -o obj/JeuSDL.o -I ./src/SDL2/include

obj/SDLSprite.o: src/SDL2/SDLSprite.cpp src/SDL2/SDLSprite.h
	g++ -ggdb -Wall -g -c src/SDL2/SDLSprite.cpp -o obj/SDLSprite.o -I ./src/SDL2/include 

obj/SDLEvent.o: src/SDL2/SDLEvent.cpp src/SDL2/SDLEvent.h
	g++ -ggdb -Wall -g -c src/SDL2/SDLEvent.cpp -o obj/SDLEvent.o $(CXXFLAGS)
obj/Game.o: src/Game.cpp src/Game.h src/Personage.h src/Terrain.h
	g++ -ggdb -g -c src/Game.cpp -o obj/Game.o 

obj/Maison.o: src/Maison.cpp src/Maison.h
	g++ -ggdb -c src/Maison.cpp -o obj/Maison.o

clean:
	rm -f obj/*.o bin/game bin/SDL2jeu