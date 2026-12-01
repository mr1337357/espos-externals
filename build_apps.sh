. add_toolchain_to_path.sh
export CC=xtensa-esp32s3-elf-gcc 
cd apps
make coreutils io_apps test sys
