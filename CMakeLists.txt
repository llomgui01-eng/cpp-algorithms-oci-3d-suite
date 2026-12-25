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

add_executable(souris3dbms_oracle_bench
    bench_oracle_cpp.cpp
    linux-compat/static_globals.cpp
    linux-compat/static_globals.cpp
    linux-compat/oci_stubs.cpp
    core-structures/Classb.cpp
    core-structures/cmaths.cpp
    graphics-3d-engine/igraph.cpp
    oci-rdbms-engine/Applirdbms.cpp
    oci-rdbms-engine/Process.cpp
)
target_include_directories(souris3dbms_oracle_bench PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/linux-compat
    ${CMAKE_CURRENT_SOURCE_DIR}/core-structures
    ${CMAKE_CURRENT_SOURCE_DIR}/graphics-3d-engine
    ${CMAKE_CURRENT_SOURCE_DIR}/oci-rdbms-engine
    /opt/oracle/instantclient_21_15/sdk/include
)
target_link_directories(souris3dbms_oracle_bench PRIVATE /opt/oracle/instantclient_21_15)
target_compile_definitions(souris3dbms_oracle_bench PRIVATE REAL_ORACLE_OCI)
target_link_libraries(souris3dbms_oracle_bench PRIVATE clntsh m pthread)
