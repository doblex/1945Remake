cmake_minimum_required(VERSION 4.0)
project(GameApp1945 LANGUAGES C)

file(GLOB_RECURSE SOURCES src/*.c)

add_executable(GameApp ${SOURCES})
target_include_directories(GameApp PRIVATE include)

target_link_directories(GameApp PRIVATE lib)
target_link_libraries(GameApp PRIVATE raylibdll)

add_custom_command(TARGET GameApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
       ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:GameApp>)

add_custom_command(TARGET GameApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
       ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:GameApp>/resources)
