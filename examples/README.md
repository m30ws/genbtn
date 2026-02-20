# Building
These are just some quick snippets for building (Raylib) projects.

## Raylib in known place
`gcc test1.c -o test1 -I.. -lraylib`

## The usual (dynamically-linked) build (on Windows)
`gcc test1.c -o test1 -I.. -I "%RAYLIB_DIR%\include\" -L "%RAYLIB_DIR%\lib\" -lraylib`

## Static build (on Windows)
`gcc test1.c -o test1 -I.. -I "%RAYLIB_DIR%\include\" -L "%RAYLIB_DIR%\lib\" -lraylib -lgdi32 -luser32 -lshell32 -static`
