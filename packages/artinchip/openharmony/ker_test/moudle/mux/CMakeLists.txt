# third_party/openharmony/adaptor/os/CMakeLists.txt
message(STATUS "LOADING: os_mux_test")

zephyr_library_named(os_mux_test)
zephyr_library_sources(
    src/It_los_mutex_001.c
    src/It_los_mutex_002.c
    src/It_los_mutex_003.c
    src/It_los_mutex_004.c
    src/It_los_mutex_005.c
    src/It_los_mutex_006.c
    src/It_los_mutex_007.c
    src/It_los_mutex_008.c
    src/It_los_mutex_009.c
    src/It_los_mutex_010.c
    src/It_los_mutex_011.c
    src/It_los_mutex_012.c
    # src/It_los_mutex_013.c
    # src/It_los_mutex_014.c
    # src/It_los_mutex_015.c
    # src/It_los_mutex_016.c
    # src/It_los_mutex_017.c
    # src/It_los_mutex_018.c
    # src/It_los_mutex_019.c
    # src/It_los_mutex_020.c
    src/It_los_mutex_023.c
    # src/It_los_mutex_026.c
    # src/It_los_mutex_027.c
    # src/It_los_mutex_029.c
    # src/It_los_mutex_031.c
    src/It_los_mux.c
)

# 设置头文件目录
target_include_directories(os_mux_test
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    ./../../../include
    ./../../include
)

# 链接 zephyr_interface
target_link_libraries(os_mux_test PRIVATE 
    zephyr_interface
)