set -x

rm test2.dll test2.lib
x86_64-w64-mingw32-gcc main.c -o test2.dll -fPIC -shared -fvisibility=hidden -Wl,--output-def,test2.def