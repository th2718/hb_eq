EXEC = hb_eq
CLIB = -lm -lasound

.PHONY: clean

$(EXEC): hb_eq.c audio.c audio.h filter.c filter.h
	gcc -o $@ $(filter %.c, $^) $(CLIB)

clean:
	rm -f $(EXEC)
