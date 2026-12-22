set -x

x86_64-w64-mingw32-gcc test.c -static -o test.out -I./fftw3/include -I./cjson/include -L. -lcgen -L./cjson/lib -lcjson -L./fftw3/lib -lfftw3 -lm

set +x