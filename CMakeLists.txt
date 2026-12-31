cmake_minimum_required(VERSION 3.16)
project(NF06_project C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Tous les fichiers src/*.c sauf main.c
file(GLOB LIB_SRCS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")
list(REMOVE_ITEM LIB_SRCS "${CMAKE_SOURCE_DIR}/src/main.c")

# Exécutable principal
add_executable(app "${CMAKE_SOURCE_DIR}/src/main.c" ${LIB_SRCS})
target_include_directories(app PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Un exécutable séparé par fichier dans test/
file(GLOB TEST_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/test/*.c")
foreach(test_src ${TEST_FILES})
    get_filename_component(test_name ${test_src} NAME_WE)
    add_executable(${test_name} ${test_src} ${LIB_SRCS})
    target_include_directories(${test_name} PRIVATE "${CMAKE_SOURCE_DIR}/include")
endforeach()