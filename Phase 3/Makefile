all: main

# Lien pour executer tout les fichiers 
main: main.o Instruction.o Memory.o
	g++ -Wall -Wextra -Wpedantic -std=c++23 main.o Instruction.o Memory.o -o main

# Compilation de main.cpp
main.o: main.cpp Instruction.hpp Register.hpp Memory.hpp
	g++ -Wall -Wextra -Wpedantic -std=c++23 -c main.cpp -o main.o

# Compilation de Instruction.cpp
Instruction.o: Instruction.cpp Instruction.hpp 
	g++ -Wall -Wextra -Wpedantic -std=c++23 -c Instruction.cpp -o Instruction.o

#Compilation de Memory.cpp
Memory.o: Memory.cpp Memory.hpp
	g++ -Wall -Wextra -Wpedantic -std=c++23 -c Memory.cpp -o Memory.o

#Execution du test3.py
test: main 
	python3 tests3.py ./main

#Supression des fichiers 
clean:
	rm -f *.o main

