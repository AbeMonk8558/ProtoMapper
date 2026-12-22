set +x
cd ~/cartogram/go_cart_lib/cartogram_generator/build

set -x
make rebuild

set +x
cd ~/cartogram/libtest
./build_win_test.sh

echo -en "\n\n*******PROGRAM OUTPUT*******\n\n"
./test.out


