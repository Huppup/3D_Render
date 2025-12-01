build:
	g++ -o run src/main.cpp $(pkg-config --cflags --libs sdl2) -lSDL2 -lSDL2_image

run:
	./run

clean:
	rm run

