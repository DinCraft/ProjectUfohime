IDIR = include
SDIR = src
ifeq ($(WINDOWS),true)
	CC=x86_64-w64-mingw32-gcc
	CFLAGS=-I$(IDIR) -Ilib/SDL2-mingw/SDL2-2.32.4/x86_64-w64-mingw32/include -Ilib/SDL2-mingw/SDL2-2.32.4/x86_64-w64-mingw32/include/SDL2 -Imath/include -Iraycaster/include -Itest/include -Iklib/include
	LDLIBS = -lm -Llib/SDL2-mingw/SDL2-2.32.4/x86_64-w64-mingw32/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
	EXE = main.exe
	MACRO = -DWINDOWS
	ODIR = obj/windows
else
	CC=gcc
	CFLAGS=-I$(IDIR) -Ilib/SDL2 -Iraycaster/include -Imath/include -Itest/include -Iklib/include -g
	LDLIBS = -lm -lSDL2 -lSDL2_ttf
	EXE = main
	MACRO =
	ODIR = obj/linux
endif

_DEPS = main.h player.h renderer.h enemy.h world.h block.h bullet.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))

_SRC = main.c player.c renderer.c enemy.c world.c block.c bullet.c
SRC = $(patsubst %,$(SDIR)/%,$(_SRC))

RAYCASTER_ODIR = raycaster/$(ODIR)
RAYCASTER_OBJ = raycaster.o
RAYCASTER = $(patsubst %,$(RAYCASTER_ODIR)/%,$(RAYCASTER_OBJ))

MATH_ODIR = math/$(ODIR)
MATH_OBJ = vector2.o
MATH = $(patsubst %,$(MATH_ODIR)/%,$(MATH_OBJ))

OBJ = $(MATH) $(RAYCASTER)

TEST_OBJ = test/obj/test.o

all: $(DEPS) $(SRC)
	$(MAKE) -C math WINDOWS=$(WINDOWS)
	$(MAKE) -C raycaster WINDOWS=$(WINDOWS)
	$(CC) $(SRC) $(OBJ) $(LDLIBS) $(CFLAGS) $(MACRO) -o build/$(EXE)

windows_copy:
	rm -f /mnt/c/Users/user/Desktop/build/main.exe
	mv build/main.exe /mnt/c/Users/user/Desktop/build/

.PHONY: test

test: $(OBJ)
	$(CC) tests/test.c src/renderer.c $(OBJ) $(TEST_OBJ) -o tests/test $(LDLIBS) $(CFLAGS) && ./tests/test

clean:
	rm -f build/$(EXE)
