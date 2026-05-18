cmake_minimum_required(VERSION 3.20)
project(cppclient_native VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(JNI REQUIRED)

add_library(cppclient_native SHARED
    src/main/hv_native.cpp
    src/main/file_util.cpp
    src/modules/aimbot.cpp
    src/modules/coordlogger.cpp
    src/modules/chatlogger.cpp
    src/modules/esp.cpp
    src/modules/killaura.cpp
    src/modules/autototem.cpp
    src/modules/velocity.cpp
    src/modules/flight.cpp
    src/utils/math_utils.cpp
    src/utils/game_utils.cpp
    src/optimizations/optimizer_linux.cpp
    src/optimizations/optimizer_win.cpp
    src/optimizations/optimizer_linux_debian.cpp
    src/optimizations/optimizer_linux_redhat.cpp
    src/optimizations/optimizer_linux_arch.cpp
    src/optimizations/optimizer_cpu.cpp
    src/optimizations/optimizer_gpu.cpp
    src/optimizations/optimizer_memory.cpp
    src/optimizations/optimizer_io.cpp
    src/info/info_os.cpp
    src/info/info_cpu.cpp
    src/info/info_memory.cpp
    src/info/info_gpu.cpp
    src/info/info_kernel.cpp
    src/info/info_process.cpp
    src/info/info_disk.cpp
    src/info/info_java.cpp
    src/info/info_report.cpp
    src/info/info_bridge.cpp
    src/safe/safe_jni.cpp
    src/safe/safe_env.cpp
    src/safe/safe_file.cpp
    src/safe/safe_math.cpp
    src/safe/safe_memory.cpp
    src/safe/safe_string.cpp
    src/safe/safe_thread.cpp
    src/safe/safe_validate.cpp
    src/safe/safe_signal.cpp
)

target_include_directories(cppclient_native PRIVATE
    src
    ${JNI_INCLUDE_DIRS}
)

target_link_libraries(cppclient_native PRIVATE
    ${JNI_LIBRARIES}
)

if(APPLE)
    set_target_properties(cppclient_native PROPERTIES
        MACOSX_RPATH ON
        INSTALL_NAME_DIR "@rpath"
    )
endif()
