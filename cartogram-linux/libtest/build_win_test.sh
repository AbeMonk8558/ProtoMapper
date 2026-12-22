set -x

x86_64-w64-mingw32-gcc cJSON_git/cJSON.c -o cJSON.o -I./fftw3/include -I./cJSON_git -c
x86_64-w64-mingw32-gcc test.c -o test.o -I./fftw3/include -I./cJSON_git -c
x86_64-w64-mingw32-gcc test.o cJSON.o -static -g -o test.exe -I./fftw3/include -I./cJSON_git -L. -lcgen -L./fftw3/lib -lfftw3 -lm
rm -f cJSON.o test.o

set +x