chess: main.o board.o view.o mask.o move.o
	g++ main.o board.o view.o mask.o move.o -o chess
main.o: main.cpp board.hpp view.hpp mask.hpp move.hpp game.hpp historique.hpp rules.hpp types.hpp
	g++ -c main.cpp 
board.o: board.cpp board.hpp types.hpp
	g++ -c board.cpp
view.o: view.cpp types.hpp view.hpp 
	g++ -c view.cpp 
mask.o: mask.cpp mask.hpp types.hpp
	g++ -c mask.cpp
move.o: move.cpp move.hpp mask.hpp board.hpp view.hpp types.hpp
	g++ -c move.cpp
game.o: game.cpp game.hpp board.hpp view.hpp mask.hpp move.hpp types.hpp
	g++ -c game.cpp 
historique.o: historique.cpp historique.hpp board.hpp view.hpp types.hpp
	g++ -c historique.cpp
rules.o: rules.cpp rules.hpp move.hpp board.hpp types.hpp
	g++ -c rules.cpp
clean:
	rm -f *.o main