all: bin/game

bin:
	mkdir -p bin

obj:
	mkdir -p obj

bin/game: obj/Personnage.o obj/Terrain.o obj/main.o
	g++ -ggdb obj/Personnage.o obj/Terrain.o obj/main.o -o bin/game

obj/main.o: src/main.cpp src/Personnage.h src/Terrain.h
	g++ -ggdb -c src/main.cpp -o obj/main.o

obj/Personnage.o: src/Personnage.cpp src/Personnage.h
	g++ -ggdb -c src/Personnage.cpp -o obj/Personnage.o

obj/Terrain.o: src/Terrain.cpp src/Terrain.h
	g++ -ggdb -c src/Terrain.cpp -o obj/Terrain.o

clean:
	rm -f obj/*.o bin/game
