IFS=':' read -ra paths <<< ${PATH}

PATH=""
for path in ${paths[@]}
do
    if [[ ! $path =~ .*esp.* ]]
    then
        PATH="$path:${PATH}"
    fi
done

SCRIPT_PATH=$(dirname $(realpath ${BASH_SOURCE[0]}))

PATH=${PATH}${SCRIPT_PATH}/toolchain/bin