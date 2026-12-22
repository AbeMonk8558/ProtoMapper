set -x

gcc test.c -o test.out -I/usr/local/include/cjson -L. -lcgen -L/usr/local/lib -lcjson -lfftw3 -lm

set +x