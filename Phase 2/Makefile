all: test

main: main.o memory.o
	g++ -Wall -Wextra -Wpedantic -std=c++23 main.o memory.o -o main

main.o: main.cpp
	g++ -Wall -Wextra -Wpedantic -std=c++23 -c main.cpp -o main.o

memory.o: memory.cpp
	g++ -Wall -Wextra -Wpedantic -std=c++23 -c memory.cpp -o memory.o

test: main
	python3 tests2.py ./main

clean:
	rm -f *.o main

