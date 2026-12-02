cmake_minimum_required(VERSION 3.10)

project(gdk_pybind_core)

find_package(Python3 COMPONENTS Development REQUIRED)
find_package(pybind11 REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/adapter/genie_02/C++/include)

file(GLOB PYBIND_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
pybind11_add_module(agibot_gdk MODULE ${PYBIND_SRCS})
target_link_libraries(agibot_gdk PRIVATE gdk_adapter)

# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../python/dds.py DESTINATION gdk/lib/agibot_gdk)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../__init__.py DESTINATION gdk/lib/agibot_gdk)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../pybind DESTINATION gdk/build_dep/python)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../python/dds.py DESTINATION gdk/lib/agibot_gdk)

#for debug
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../__init__.py DESTINATION debug/lib/agibot_gdk)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../python/dds.py DESTINATION debug/lib/agibot_gdk)

if(PLATFORM STREQUAL "x86_64")
    add_custom_command(TARGET agibot_gdk POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rename
            $<TARGET_FILE:agibot_gdk>
            $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-310-x86_64-linux-gnu.so
    )

    install(TARGETS agibot_gdk DESTINATION gdk/lib/agibot_gdk)
    install(TARGETS agibot_gdk DESTINATION gdk/build_dep/cpp/x86_64/lib)

    #for debug
    install(TARGETS agibot_gdk DESTINATION debug/lib/agibot_gdk)
elseif(PLATFORM STREQUAL "r1")
    add_custom_command(TARGET agibot_gdk POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rename
        $<TARGET_FILE:agibot_gdk>
        $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-310-aarch64-linux-gnu.so
    )

    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-310-aarch64-linux-gnu.so DESTINATION gdk/lib/agibot_gdk)
    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-310-aarch64-linux-gnu.so DESTINATION gdk/build_dep/cpp/aarch64/lib)

    #for debug
    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-310-aarch64-linux-gnu.so DESTINATION debug/lib/agibot_gdk)
elseif(PLATFORM STREQUAL "thor")
    add_custom_command(TARGET agibot_gdk POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rename
        $<TARGET_FILE:agibot_gdk>
        $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-312-aarch64-linux-gnu.so
    )

    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-312-aarch64-linux-gnu.so DESTINATION gdk/lib/agibot_gdk)
    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-312-aarch64-linux-gnu.so DESTINATION gdk/build_dep/cpp/aarch64/lib)

    #for debug
    install(FILES $<TARGET_FILE_DIR:agibot_gdk>/agibot_gdk.cpython-312-aarch64-linux-gnu.so DESTINATION debug/lib/agibot_gdk)
endif()