cmake_minimum_required(VERSION 3.16)
project(Souris3DBMS_Debug C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_BUILD_TYPE Debug)

add_compile_options(-O2)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive -Wno-conversion-null -Wno-write-strings -Wno-format")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fcommon -Wno-implicit-function-declaration -Wno-incompatible-pointer-types")

include_directories(linux-compat core-structures graphics-3d-engine oci-rdbms-engine)

add_executable(souris3dbms_debug
    main_debug.cpp
    core-structures/cmaths.cpp
    core-structures/Classb.cpp core-structures/GeoMath.cpp core-structures/SigNetworks.cpp core-structures/SigSurfaces.cpp
    graphics-3d-engine/igraph.cpp
    oci-rdbms-engine/Applirdbms.cpp
    oci-rdbms-engine/Process.cpp
    linux-compat/oci_stubs.cpp
)

add_executable(souris3dbms_oracle_bench
    bench_oracle_cpp.cpp
    linux-compat/noyau_bridge.cpp
    linux-compat/noyau_bridge_c.c
    linux-compat/static_globals.cpp
    linux-compat/oci_stubs.cpp linux-compat/static_globals.cpp
    core-structures/Classb.cpp core-structures/GeoMath.cpp core-structures/SigNetworks.cpp core-structures/SigSurfaces.cpp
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
    /home/maint/libnoyau-dso-etl/src
    /opt/oracle/instantclient_21_15/sdk/include
    /opt/oracle/instantclient_21_15/precomp/public
)
target_link_directories(souris3dbms_oracle_bench PRIVATE
    /home/maint/libnoyau-dso-etl/build
    /opt/oracle/instantclient_21_15
)
target_link_libraries(souris3dbms_oracle_bench PRIVATE noyau clntsh m pthread)


execute_process(COMMAND wx-config --cxxflags OUTPUT_VARIABLE WX_CXXFLAGS OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND wx-config --libs OUTPUT_VARIABLE WX_LIBS OUTPUT_STRIP_TRAILING_WHITESPACE)
separate_arguments(WX_CXXFLAGS_LIST UNIX_COMMAND "${WX_CXXFLAGS}")
separate_arguments(WX_LIBS_LIST UNIX_COMMAND "${WX_LIBS}")

add_executable(souris3dbms_gui
    main_gui.cpp
    core-structures/cmaths.cpp
    core-structures/Classb.cpp core-structures/GeoMath.cpp core-structures/SigNetworks.cpp core-structures/SigSurfaces.cpp
    graphics-3d-engine/igraph.cpp
    oci-rdbms-engine/Applirdbms.cpp
    oci-rdbms-engine/Process.cpp
    linux-compat/oci_stubs.cpp
    linux-compat/static_globals.cpp
)
target_compile_definitions(souris3dbms_gui PRIVATE USE_WX_GUI)
target_compile_options(souris3dbms_gui PRIVATE ${WX_CXXFLAGS_LIST})
target_link_libraries(souris3dbms_gui PRIVATE ${WX_LIBS_LIST})
