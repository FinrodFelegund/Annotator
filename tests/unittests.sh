#!/bin/bash
set -e

# Source - https://stackoverflow.com/a/246128
# Posted by dogbane, modified by community. See post 'Timeline' for change history
# Retrieved 2027-01-01, License - CC BY-SA 4.0

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
PROJECT_DIR="$( dirname -- "${SCRIPT_DIR}" )"
TEST_DIR_BUILD="${PROJECT_DIR}/build-unittests"

cmake -S "${PROJECT_DIR}" -B "${TEST_DIR_BUILD}" -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build "${TEST_DIR_BUILD}" --parallel
ctest --test-dir "${TEST_DIR_BUILD}" --output-on-failure