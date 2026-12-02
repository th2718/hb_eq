EXEC = hb_eq
CFLAGS = -pthread $(shell pkg-config --cflags gtk4)
CLIB = -lm -lasound $(shell pkg-config --libs gtk4)

.PHONY: clean

$(EXEC): hb_eq.c audio.c audio.h filter.c filter.h ui.c ui.h
	gcc -o $@ $(filter %.c, $^) $(CFLAGS) $(CLIB)

clean:
	rm -f $(EXEC)
