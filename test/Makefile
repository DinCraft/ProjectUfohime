IDIR = include
SDIR = src
CC=gcc
CFLAGS=-I$(IDIR) -I../math/include

ODIR=obj

#LDFLAGS = -L/usr/local/lib
LDLIBS = -lm

_DEPS = test.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))

_OBJ = test.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

build: $(OBJ)

clean:
	rm -f $(OBJ)

$(ODIR)/%.o: $(SDIR)/%.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)
