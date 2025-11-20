message(STATUS "LOADING: os_task_test")

zephyr_library_named(os_task_test)
zephyr_library_sources(
    src/It_los_task.c
    src/It_los_task_001.c
    src/It_los_task_002.c
    src/It_los_task_003.c
    src/It_los_task_004.c
    src/It_los_task_005.c
    src/It_los_task_006.c
    src/It_los_task_007.c
    src/It_los_task_008.c
    src/It_los_task_010.c
    src/It_los_task_011.c
    src/It_los_task_012.c
    src/It_los_task_013.c
    src/It_los_task_014.c
    src/It_los_task_015.c
    src/It_los_task_016.c
    src/It_los_task_017.c
    src/It_los_task_018.c
    src/It_los_task_019.c
    src/It_los_task_020.c
    src/It_los_task_021.c
    src/It_los_task_022.c
    # src/It_los_task_023.c
    src/It_los_task_024.c
    src/It_los_task_025.c
    # src/It_los_task_026.c
    # src/It_los_task_027.c
    # src/It_los_task_028.c
    # src/It_los_task_029.c
    # src/It_los_task_030.c
    # src/It_los_task_031.c
    # src/It_los_task_032.c
    # src/It_los_task_033.c
    # src/It_los_task_034.c
    # src/It_los_task_035.c
    # src/It_los_task_036.c
    # src/It_los_task_037.c
    # src/It_los_task_038.c
    # src/It_los_task_039.c
    # src/It_los_task_040.c
    # src/It_los_task_041.c
    # src/It_los_task_042.c
    # src/It_los_task_043.c
    # src/It_los_task_046.c
    # src/It_los_task_047.c
    # src/It_los_task_048.c
    # src/It_los_task_049.c
    # src/It_los_task_050.c
    # src/It_los_task_051.c
    # src/It_los_task_052.c
    # src/It_los_task_053.c
    # src/It_los_task_054.c
    # src/It_los_task_055.c
    # src/It_los_task_056.c
    # src/It_los_task_057.c
    # src/It_los_task_058.c
    # src/It_los_task_059.c
    # src/It_los_task_060.c
    # src/It_los_task_061.c
    # src/It_los_task_062.c
    # src/It_los_task_063.c
    # src/It_los_task_064.c
    # src/It_los_task_065.c
    # src/It_los_task_066.c
    # src/It_los_task_067.c
    # src/It_los_task_068.c
    # src/It_los_task_069.c
    # src/It_los_task_070.c
    # src/It_los_task_071.c
    # src/It_los_task_072.c
    # src/It_los_task_073.c
    # src/It_los_task_074.c
    # src/It_los_task_075.c
    # src/It_los_task_076.c
    # src/It_los_task_077.c
    # src/It_los_task_078.c
    # src/It_los_task_079.c
    # src/It_los_task_080.c
    # src/It_los_task_081.c
    # src/It_los_task_082.c
    # src/It_los_task_083.c
    # src/It_los_task_084.c
    # src/It_los_task_085.c
    # src/It_los_task_086.c
    # src/It_los_task_087.c
    # src/It_los_task_088.c
    # src/It_los_task_089.c
    # src/It_los_task_090.c
    # src/It_los_task_091.c
    # src/It_los_task_092.c
    # src/It_los_task_093.c
    # src/It_los_task_094.c
    # src/It_los_task_095.c
    # src/It_los_task_096.c
    # src/It_los_task_097.c
    # src/It_los_task_098.c
    # src/It_los_task_099.c
    # src/It_los_task_100.c
    # src/It_los_task_101.c
    # src/It_los_task_102.c
    # src/It_los_task_103.c
    # src/It_los_task_104.c
    # src/It_los_task_105.c
    # src/It_los_task_106.c
    # src/It_los_task_107.c
    # src/It_los_task_108.c
    # src/It_los_task_109.c
    # src/It_los_task_110.c
    # src/It_los_task_111.c
    # src/It_los_task_112.c
    # src/It_los_task_113.c
    # src/It_los_task_114.c
    # src/It_los_task_115.c
    # src/It_los_task_116.c
    # src/It_los_task_117.c
    # src/It_los_task_118.c
    # src/It_los_task_119.c
    # src/It_los_task_120.c
    # src/It_los_task_121.c
    # src/It_los_task_122.c
    # src/It_los_task_123.c
    # src/It_los_task_124.c
    # src/It_los_task_125.c
    # src/It_los_task_126.c
    # src/It_los_task_127.c
    # src/It_los_task_128.c
    # src/It_los_task_129.c
    # src/It_los_task_130.c
)

# 设置头文件目录
target_include_directories(os_task_test
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    ./../../../include
    ./../../include
)

# 链接 zephyr_interface
target_link_libraries(os_task_test PRIVATE 
    zephyr_interface
)