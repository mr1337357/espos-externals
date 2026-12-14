GCC=$(which xtensa-esp32s3-elf-gcc)

if [ -z "${GCC}" ]
then
    echo "this script cannot find xtensa-esp32s3-elf-gcc. Perhaps run export.sh from ESP-IDF?"
    exit 1
fi

GCC_LOC=$(dirname ${GCC})/..

if [ -d "toolchain" ]
then
    rm -r toolchain
fi
mkdir toolchain

cp -r ${GCC_LOC} toolchain

. add_toolchain_to_path.sh

pushd libc > /dev/null

CC="xtensa-esp32s3-elf-gcc" CFLAGS="-nostdlib -fPIC -fPIE" make
CC="xtensa-esp32s3-elf-gcc" CFLAGS="-nostdlib" make dummy.o

popd > /dev/null

cp libc/libc.a $(xtensa-esp32s3-elf-gcc -print-file-name=libc.a)
cp libc/dummy.o $(xtensa-esp32s3-elf-gcc -print-file-name=crt0.o)

#echo "#define CONFIG_VFS_SUPPORT_TERMIOS" > toolchain/xtensa-esp-elf/include/sys/termios.h
#cat ${IDF_PATH}/components/esp_libc/platform_include/sys/termios.h >> toolchain/xtensa-esp-elf/include/sys/termios.h
#cat ${IDF_PATH}/components/lwip/include/lwip/sockets.h >> toolchain/xtensa-esp-elf/include/sys/socket.h

#cp -r $IDF_INC toolchain/xtensa-esp-elf/include/
cp -r libc/inc/* toolchain/xtensa-esp-elf/include/

SPECSDIR=$(realpath $(dirname $(xtensa-esp32s3-elf-gcc  -print-libgcc-file-name))/..)
xtensa-esp32s3-elf-gcc -dumpspecs > specs
awk 'found { $0 = "-q " $0; found = 0 } /\*link:/ { found = 1 } 1' specs > ${SPECSDIR}/specs

#cp libc/libc.a toolchain/
