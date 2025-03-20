all: bin/game

bin:
	mkdir -p bin

obj:
	mkdir -p obj

bin/game: obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/main.o
	g++ -ggdb obj/Personage.o obj/Terrain.o obj/Case.o obj/Game.o obj/main.o -o bin/game

obj/main.o: src/main.cpp src/Personage.h src/Terrain.h src/Game.h
	g++ -ggdb -c src/main.cpp -o obj/main.o

obj/Game.o: src/Game.cpp src/Game.h src/Personage.h src/Terrain.h 
	g++ -ggdb -c src/Game.cpp -o obj/Game.o

obj/Personage.o: src/Personage.cpp src/Personage.h
	g++ -ggdb -c src/Personage.cpp -o obj/Personage.o

obj/Terrain.o: src/Terrain.cpp src/Terrain.h src/Case.h 
	g++ -ggdb -c src/Terrain.cpp -o obj/Terrain.o 

obj/Case.o: src/Case.cpp src/Case.h
	g++ -ggdb -c src/Case.cpp -o obj/Case.o

clean:
	rm -f obj/*.o bin/game
