CC=gcc
CFLAGS=-Wall -O3
INCLUDES=-I/opt/X11/include
LDFLAGS=-L/opt/X11/lib -lX11 -lm

SRC=.

all: galsim_v0 galsim_v1 galsim_v2 galsim_v3 galsim_v4 galsim_v5 galsim_v6

graphics.o: $(SRC)/graphics.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/graphics.c -o $@

galsim_v0.o: $(SRC)/galsim_v0.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v0.c -o $@

galsim_v1.o: $(SRC)/galsim_v1.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v1.c -o $@

galsim_v2.o: $(SRC)/galsim_v2.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v2.c -o $@

galsim_v3.o: $(SRC)/galsim_v3.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v3.c -o $@

galsim_v4.o: $(SRC)/galsim_v4.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v4.c -o $@

galsim_v5.o: $(SRC)/galsim_v5.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v5.c -o $@

galsim_v6.o: $(SRC)/galsim_v6.c $(SRC)/graphics.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $(SRC)/galsim_v6.c -o $@

galsim_v0: galsim_v0.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v1: galsim_v1.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v2: galsim_v2.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v3: galsim_v3.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v4: galsim_v4.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v5: galsim_v5.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)

galsim_v6: galsim_v6.o graphics.o
	$(CC) -o $@ $^ $(LDFLAGS)


clean:
	rm -f *.o galsim_v0 galsim_v1 galsim_v2 galsim_v3 galsim_v4 galsim_v5 galsim_v6
