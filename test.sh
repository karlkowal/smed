#!/usr/bin/env bash
bash ./build.sh && 
ctest --test-dir build --output-on-failure