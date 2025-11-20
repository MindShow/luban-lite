message(STATUS "LOADING: os_sem_test")

zephyr_library_named(os_sem_test)
zephyr_library_sources(
    src/It_los_sem.c
    src/It_los_sem_001.c
    src/It_los_sem_002.c
    src/It_los_sem_003.c
    # src/It_los_sem_004.c
    # src/It_los_sem_005.c
    src/It_los_sem_006.c
    src/It_los_sem_007.c
    # src/It_los_sem_008.c
    src/It_los_sem_009.c
    # src/It_los_sem_010.c
    # src/It_los_sem_011.c
    # src/It_los_sem_012.c
    # src/It_los_sem_013.c
    # src/It_los_sem_014.c
    # src/It_los_sem_015.c
    # src/It_los_sem_016.c
    # src/It_los_sem_017.c
    # src/It_los_sem_018.c
    # src/It_los_sem_019.c
    # src/It_los_sem_020.c
    # src/It_los_sem_021.c
    # src/It_los_sem_022.c
    # src/It_los_sem_023.c
    # src/It_los_sem_024.c
    # src/It_los_sem_025.c
    # src/It_los_sem_026.c
    # src/It_los_sem_027.c
    # src/It_los_sem_028.c
    # src/It_los_sem_029.c
    # src/It_los_sem_030.c
    # src/It_los_sem_031.c
    # src/It_los_sem_032.c
    # src/It_los_sem_033.c
    # src/It_los_sem_034.c
    # src/It_los_sem_035.c
    # src/It_los_sem_036.c
    # src/It_los_sem_037.c
    # src/It_los_sem_038.c
    # src/It_los_sem_039.c
    # src/It_los_sem_040.c
    # src/it_los_sem_041.c
    # src/it_los_sem_042.c
    # src/it_los_sem_043.c
)

# 设置头文件目录
target_include_directories(os_sem_test
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    ./../../../include
    ./../../include
)

# 链接 zephyr_interface
target_link_libraries(os_sem_test PRIVATE 
    zephyr_interface
)