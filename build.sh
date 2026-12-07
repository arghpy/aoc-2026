#!/usr/bin/env bash

ARG_DAY="${1:-all}"

if ! [[ "${ARG_DAY}" =~ ^day[0-9]+|all ]]; then
  echo "Wrong argument!"
  echo "ARG_DAY: ${ARG_DAY}"
  echo "Expected: ^day[0-9]+"
fi

mkdir -p build/
if [[ "${ARG_DAY}" == "all" ]]; then
  for dir in $(find src/ -type d -name 'day*'); do
    DAY="$(basename "${dir}")"
    echo "-----------------${DAY}-----------------"
    pushd "${dir}" &>/dev/null || exit 1
    gcc -o "./../../build/${DAY}" main.c -I./../../thirdparty/utils/c && "./../../build/${DAY}"
    popd &>/dev/null || exit 1
    echo -e "----------------------------------------\n\n"
  done
else
  DIR="$(find src/ -type d -name "${ARG_DAY}")"
  if [[ -z "${DIR}" ]]; then
    echo "Src directory not found."
    echo "Available src directories:"
    find src/ -maxdepth 1 -type d | grep "day"
    exit 1
  fi

  pushd "${DIR}" &> /dev/null || exit 1
  gcc -o "./../../build/${ARG_DAY}" main.c -I./../../thirdparty/utils/c && "./../../build/${ARG_DAY}"
  popd &> /dev/null || exit 1
fi
