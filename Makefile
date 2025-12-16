CC = g++
CFLAGS = -std=c++11 -Wall -O2 -Wno-narrowing
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
RAYLIB_INCLUDE = /usr/include
RAYLIB_LIB = /usr/lib64
CFLAGS += -I$(RAYLIB_INCLUDE)
LDFLAGS = -L$(RAYLIB_LIB)
SRC = src/main.cpp src/player.cpp src/weapon.cpp src/enemy.cpp src/world.cpp
OBJ = $(SRC:src/%.cpp=build/%.o)
	TARGET = build/fps_game
	all: $(TARGET)
	$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS) $(LIBS)

build/%.o: src/%.cpp
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build/*

run: $(TARGET)
	./$(TARGET)

# Compile cepat
quick:
	g++ -std=c++11 -Wall -O2 -I/usr/include \
		src/main.cpp src/player.cpp src/weapon.cpp src/enemy.cpp src/world.cpp \
		-o fps_game -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

.PHONY: all clean run quick
