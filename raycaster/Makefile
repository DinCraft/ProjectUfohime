IDIR = include
SDIR = src
CC=gcc
CFLAGS=-I$(IDIR) -I../test/include -I../math/include -I../include
LDLIBS = -lm

ifeq ($(WINDOWS),true)
	CC=x86_64-w64-mingw32-gcc
	ODIR=obj/windows
else
	CC=gcc
	ODIR=obj/linux
endif

_DEPS = raycaster.h map.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))

_OBJ = raycaster.o map.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

TEST_OBJ = ../test/obj/test.o

_MATH_OBJ = vector2.o
MATH_OBJ = $(patsubst %,../math/$(ODIR)/%,$(_MATH_OBJ))

all: $(OBJ)

test: $(OBJ)
	$(CC) tests/test.c $(OBJ) $(TEST_OBJ) $(MATH_OBJ) -o tests/test $(LDLIBS) $(CFLAGS) && ./tests/test

$(ODIR)/%.o: $(SDIR)/%.c $(DEPS) | $(ODIR)
	$(CC) -c -o $@ $< $(CFLAGS)

$(ODIR):
	mkdir -p $@

clean:
	rm -f $(OBJ)

