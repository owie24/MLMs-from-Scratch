output: slr.o mlr.o matrix.o
	g++ -std=c++17 -I ../include/ -pthread -o slr slr.o
	g++ -std=c++17 -I ../include/ -pthread -o mlr mlr.o matrix.o

slr.o: ../slr.cpp
	g++ -std=c++17 -I ../include/ -pthread -c -g ../slr.cpp

mlr.o: ../mlr.cpp
	g++ -std=c++17 -I ../include/ -pthread -c -g ../mlr.cpp

matrix.o: ../matrix.cpp
	g++ -std=c++17 -I ../include/ -pthread -c -g ../matrix.cpp