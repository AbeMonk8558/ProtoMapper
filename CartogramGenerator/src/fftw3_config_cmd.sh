set -x

cd ./fftw-3.3.10
./configure CC=x86_64-w64-mingw32-gcc --prefix=./fftw3 --enable-threads --with-combined-threads
make
make install
cd ..

# --with-slow-timer avoids the need for the function gettimeofday(), which isn't present on Windows (don't need to do this)
# More info: (https://www.fftw.org/fftw2_doc/fftw_6.html) -> (under section "Customizing the timer")