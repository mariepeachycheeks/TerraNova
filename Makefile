all: bin/game

bin:
	mkdir -p bin

obj:
	mkdir -p obj

bin/game: obj/Personage.o obj/Terrain.o obj/Case.o obj/main.o obj/Maison.o
	g++ -ggdb obj/Personage.o obj/Terrain.o obj/Case.o obj/main.o obj/Maison.o -o bin/game
	
obj/main.o: src/main.cpp src/Personage.h src/Terrain.h
	g++ -ggdb -c src/main.cpp -o obj/main.o

obj/Personage.o: src/Personage.cpp src/Personage.h
	g++ -ggdb -c src/Personage.cpp -o obj/Personage.o

obj/Terrain.o: src/Terrain.cpp src/Terrain.h src/Case.h 
	g++ -ggdb -c src/Terrain.cpp -o obj/Terrain.o 

obj/Case.o: src/Case.cpp src/Case.h
	g++ -ggdb -c src/Case.cpp -o obj/Case.o

obj/Maison.o: src/Maison.cpp src/Maison.h
	g++ -ggdb -c src/Maison.cpp -o obj/Maison.o

clean:
	rm -f obj/*.o bin/game
