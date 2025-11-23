DIMENTION=2048
HEIGHT=$(DIMENTION)
WIDTH=$(DIMENTION)

all: setup SIMD

setup:
	echo HEIGHT: $(HEIGHT)
	echo WIDTH: $(WIDTH)
	echo "methode  :  answer  : time"

cuda:
	nvcc main.cu cpp_2/Timer.cpp -o app.exe -DHEIGHT=$(HEIGHT) -DWIDTH=$(WIDTH)
	./app.exe

SIMD:
	g++ cpp_2/main.cpp cpp_2/Timer.cpp -o app.exe -DHEIGHT=$(HEIGHT) -DWIDTH=$(WIDTH)
	./app.exe

.SILENT:
