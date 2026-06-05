cmake_minimum_required(VERSION 3.25)

project(BasicRDFGraphComparator VERSION 0.1.0 LANGUAGES C)

add_subdirectory(src)

#no testing
enable_testing()
add_subdirectory(test)
