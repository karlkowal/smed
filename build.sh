#Line one configures the project and generatsbuilding instructions. Picks the compiler, reads CMakeLists.txt
#Line two uses the instructions to compile to objects files that gets linked and creats the runnable.

#!/usr/bin/env bash
cmake -S . -B build &&
cmake --build build