cmake_minimum_required(VERSION 3.16)
project(Souris3DBMS_Debug CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_BUILD_TYPE Debug)

add_compile_options(-g -O0 -fpermissive -Wno-conversion-null -Wno-write-strings -Wno-format)

include_directories(linux-compat core-structures graphics-3d-engine oci-rdbms-engine)

add_executable(souris3dbms_debug
    main_debug.cpp
    core-structures/cmaths.cpp
    core-structures/Classb.cpp
    graphics-3d-engine/igraph.cpp
    oci-rdbms-engine/Applirdbms.cpp
    oci-rdbms-engine/Process.cpp
    linux-compat/oci_stubs.cpp
)
