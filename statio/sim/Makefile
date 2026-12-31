# STATIO VNA firmware simulator (host build)
CC ?= cc
CFLAGS ?= -O2 -std=c99 -Wall -Wextra -Wno-unused-parameter
SRC = ../src/sv_gfx.c ../src/sv_theme.c ../src/sv_meas.c ../src/sv_ui.c ../src/sv_fonts.c ../src/sv_lang.c ../src/sv_s1p.c ../src/sv_touch.c sim_main.c

statio-vna-sim: $(SRC) ../src/*.h
	$(CC) $(CFLAGS) -o $@ $(SRC) -lm

clean:
	rm -f statio-vna-sim
