# Журнал команд и вывода PowerShell

```text
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> g++ -std=c++17 -Wall -Wextra -Waddress-of-packed-member mixed.cpp -o mixed.exe
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\mixed.exe
Mixed size: 32 bytes
Mixed alignment: 8
Mixed offsets: a=0, b=4, c=8, d=16, e=24

MixedPacked size: 16 bytes
MixedPacked alignment: 1
MixedPacked offsets: a=0, b=1, c=5, d=6, e=14

Sum of field sizes: 16 bytes
Address of packed d: 0xd30d3ff8b6
Address of packed d modulo alignof(double): 6
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> g++ -std=c++17 -O3 -fopt-info-vec-optimized particles.cpp -o particles.exe
particles.cpp:32:56: optimized: basic block part vectorized using 16 byte vectors
particles.cpp:50:37: optimized: loop vectorized using 16 byte vectors
particles.cpp:38:22: optimized: basic block part vectorized using 16 byte vectors
particles.cpp:43:20: optimized: basic block part vectorized using 8 byte vectors
particles.cpp:57:38: optimized: basic block part vectorized using 16 byte vectors
particles.cpp:81:31: optimized: loop vectorized using 16 byte vectors
particles.cpp:81:31: optimized: loop vectorized using 8 byte vectors
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=41.3397 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe soa 10000000
soa N=10000000 sizeof(Particle)=28 step_ms=25.5011 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=41.6523 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe soa 10000000
soa N=10000000 sizeof(Particle)=28 step_ms=26.0868 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=40.4891 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe soa 10000000
soa N=10000000 sizeof(Particle)=28 step_ms=26.2241 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=42.1405 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe soa 10000000
soa N=10000000 sizeof(Particle)=28 step_ms=26.2761 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=40.4431 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe soa 10000000
soa N=10000000 sizeof(Particle)=28 step_ms=26.1144 checksum=15383381357.1875
PS C:\Users\piros\Desktop\COMPILATORS\compilers\lab4> .\particles.exe aos 10000000
aos N=10000000 sizeof(Particle)=28 step_ms=39.8521 checksum=15383381357.1875
```
