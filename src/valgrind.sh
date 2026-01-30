#!/bin/sh

clear; valgrind -s --tool=memcheck --leak-check=full --show-reachable=yes ./../bin/test
