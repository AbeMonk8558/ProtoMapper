set -x

rm test1.dll test1.lib
x86_64-w64-mingw32-gcc main.c -o test1.dll -fPIC -shared -fvisibility=hidden -Wl,--output-def,test1.def