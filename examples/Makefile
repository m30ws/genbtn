# CFLAGS ?= -I.. -lraylib
CFLAGS ?= -I.. -I ../../raylib_projects/raylib/build/raylib/include/ -L ../../raylib_projects/raylib/build/raylib/ -lraylib -lwinmm -lgdi32 -luser32 -lshell32 -static

.PHONY: quickbuild_all
quickbuild_all:
	gcc test1.c -o test1 $(CFLAGS)
	gcc test2.c -o test2 $(CFLAGS)
	gcc minimal.c -o minimal $(CFLAGS)

% : %.c
	gcc $^ -o $@ $(CFLAGS)
