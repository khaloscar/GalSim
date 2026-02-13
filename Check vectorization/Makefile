CC=gcc
CFLAGS=-Wall -O3
INCLUDES=-I/opt/X11/include
LDFLAGS=-L/opt/X11/lib -lX11 -lm

SRC=.

all: galsim_v7

graphics.o: $(SRC)/graphics.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/graphics.c

galsim_v7.o: $(SRC)/galsim_v7.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -fopt-info-vec-optimized=vec_optimized.log -c $(SRC)/galsim_v7.c

galsim_v7: galsim_v7.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

clean:
	rm -f *.o galsim_v0 galsim_v1 galsim_v2 galsim_v3 galsim_v4 galsim_v5 galsim_v6 galsim_v7
