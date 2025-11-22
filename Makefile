all:
	g++ main.cpp Timer.cpp -o app.exe -march=corei7 -march=native -O0
	./app.exe 