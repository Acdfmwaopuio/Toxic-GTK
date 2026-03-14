# Toxic UI 状态机演示程序 CMake 配置

cmake_minimum_required(VERSION 3.10)
project(toxic-state-machine-demo
    VERSION 0.1.0
    DESCRIPTION "Toxic UI State Machine Demo - GTK visualization"
    LANGUAGES C
)

# 编译器设置
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# 编译器警告
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wshadow -Wpointer-arith -Wcast-qual")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wstrict-prototypes -Wmissing-prototypes")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O0 -DDEBUG")
endif()

# 查找 GTK3
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

if(NOT GTK3_FOUND)
    message(FATAL_ERROR "GTK3 not found. Please install GTK3 development libraries.")
endif()

# 包含目录
include_directories(
    .
    states
    ${GTK3_INCLUDE_DIRS}
)

# 源代码文件
set(DEMO_SOURCES
    main.c
    state_machine_window.c
    states/state_manager.c
)

# 创建可执行文件
add_executable(toxic-state-machine-demo ${DEMO_SOURCES})

# 链接库
target_link_libraries(toxic-state-machine-demo
    ${GTK3_LIBRARIES}
)

# 安装目标（可选）
install(TARGETS toxic-state-machine-demo
    RUNTIME DESTINATION bin
)

message(STATUS "Toxic UI State Machine Demo configured")
message(STATUS "  GTK3 found: ${GTK3_VERSION}")
message(STATUS "  Build type: Demo application")