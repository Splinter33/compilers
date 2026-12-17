# Полный вывод терминала

```text
piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ gcc -std=c11 -Wall -Wextra mark_sweep.c -o mark_sweep.exe

piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ ./mark_sweep.exe
Mark-and-Sweep: freed 2, kept A and B.
After removing the root: freed 2.

piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ gcc -std=c11 -Wall -Wextra copying_gc.c -o copying_gc.exe

piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ ./copying_gc.exe
Copying GC: moved 2 objects and preserved the cycle.
Expected out-of-memory result when all four slots are live.
Allocation succeeded after dropping one root.

piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ gcc -std=c11 -Wall -Wextra generational_gc.c -o generational_gc.exe

piros@DESKTOP-A8U66A6 MINGW64 ~/Desktop/COMPILATORS/compilers/lab5 (lab5)
$ ./generational_gc.exe
Minor GC: P and Y promoted, temporary objects collected.
Major GC: reclaimed P and Y, kept Z.
```
