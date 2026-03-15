# Toxic-GTK CMake 配置文件
# 纯 C + GTK + libtoxcore 图形化 Tox 客户端

cmake_minimum_required(VERSION 3.10)
project(toxic-gtk
    VERSION 0.1.0
    DESCRIPTION "GTK-based Tox client written in pure C"
    LANGUAGES C
)

# 项目选项
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(BUILD_TESTS "Build tests" ON)
option(ENABLE_DEBUG "Enable debug symbols and assertions" ON)
option(ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers" OFF)

# 编译器设置
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# 编译器警告
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wshadow -Wpointer-arith -Wcast-qual")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wstrict-prototypes -Wmissing-prototypes")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wunreachable-code -Wconversion")
    
    if(ENABLE_DEBUG)
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O0 -DDEBUG")
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -D_GNU_SOURCE")
    else()
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -DNDEBUG")
    endif()
    
    if(ENABLE_SANITIZERS)
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address,undefined")
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-omit-frame-pointer")
    endif()
endif()

# 查找依赖包
find_package(PkgConfig REQUIRED)

# GTK3 依赖
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
if(NOT GTK3_FOUND)
    message(FATAL_ERROR "GTK3 not found. Install libgtk-3-dev or gtk3-devel")
endif()

# libtoxcore 依赖（通过 libtoxic）
# 添加 libtoxic 子模块
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/libtoxic)
    add_subdirectory(libtoxic)
    set(LIBTOXIC_FOUND TRUE)
    message(STATUS "libtoxic found: ${CMAKE_CURRENT_SOURCE_DIR}/libtoxic")
else()
    # 尝试使用系统安装的 libtoxic
    pkg_check_modules(LIBTOXIC libtoxic)
    if(LIBTOXIC_FOUND)
        message(STATUS "libtoxic found via pkg-config")
    else()
        message(WARNING "libtoxic not found, network features disabled")
        set(LIBTOXIC_FOUND FALSE)
    endif()
endif()

# 设置 toxcore 依赖（通过 libtoxic 或直接使用）
if(LIBTOXIC_FOUND)
    pkg_check_modules(TOXCORE REQUIRED toxcore)
else()
    set(TOXCORE_INCLUDE_DIRS "")
    set(TOXCORE_LIBRARIES "")
endif()

# 可选依赖
pkg_check_modules(JSONGLIB json-glib-1.0)
pkg_check_modules(LIBCONFIG libconfig)
pkg_check_modules(LIBCURL libcurl)

# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${GTK3_INCLUDE_DIRS}
    ${TOXCORE_INCLUDE_DIRS}
)

if(LIBTOXIC_FOUND)
    # 添加 libtoxic 包含目录
    include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libtoxic/include)
endif()

if(JSONGLIB_FOUND)
    include_directories(${JSONGLIB_INCLUDE_DIRS})
endif()

if(LIBCONFIG_FOUND)
    include_directories(${LIBCONFIG_INCLUDE_DIRS})
endif()

# 源代码文件（简化版本 - 只包含存在的文件）
set(SOURCES
    src/main.c
    src/core/app_state.c
    src/gui/main_window.c
    src/friend_storage.c
)

# 如果 libtoxic 可用，添加集成模块
if(LIBTOXIC_FOUND)
    list(APPEND SOURCES src/toxic_integration.c)
    message(STATUS "Adding toxic_integration module")
endif()

# 头文件（简化版本 - 只包含存在的文件）
set(HEADERS
    include/toxic-gtk.h
    include/core/app_state.h
    include/gui/main_window.h
)

# 可执行文件
add_executable(toxic-gtk ${SOURCES} ${HEADERS})

# 链接库
target_link_libraries(toxic-gtk
    ${GTK3_LIBRARIES}
    m  # 数学库
)

# 如果 libtoxic 可用，链接相关库
if(LIBTOXIC_FOUND)
    target_link_libraries(toxic-gtk
        toxic
        ${TOXCORE_LIBRARIES}
        pthread
    )
    target_compile_definitions(toxic-gtk PRIVATE HAVE_LIBTOXIC)
endif()

if(JSONGLIB_FOUND)
    target_link_libraries(toxic-gtk ${JSONGLIB_LIBRARIES})
endif()

if(LIBCONFIG_FOUND)
    target_link_libraries(toxic-gtk ${LIBCONFIG_LIBRARIES})
endif()

if(LIBCURL_FOUND)
    target_link_libraries(toxic-gtk ${LIBCURL_LIBRARIES})
endif()

# 安装目标
install(TARGETS toxic-gtk
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION Applications
)

# 安装资源文件
install(DIRECTORY resources/
    DESTINATION share/toxic-gtk
    PATTERN "*.svg" EXCLUDE
)

# 安装文档
install(FILES
    README.md
    LICENSE
    DESTINATION share/doc/toxic-gtk
)

# 测试（如果启用）
if(BUILD_TESTS)
    enable_testing()
    
    # 查找 Check 单元测试框架
    find_package(Check)
    if(Check_FOUND)
        # 添加测试可执行文件
        add_executable(test-toxic-gtk
            tests/test_app_state.c
            tests/test_friend_list.c
            tests/test_message_queue.c
            tests/test_utils.c
        )
        
        target_link_libraries(test-toxic-gtk
            toxic-gtk
            ${Check_LIBRARIES}
        )
        
        add_test(NAME toxic-gtk-tests COMMAND test-toxic-gtk)
    else()
        message(WARNING "Check framework not found, tests will not be built")
    endif()
endif()

# 版本信息（暂时禁用，因为version.h.in不存在）
# configure_file(
#     ${CMAKE_CURRENT_SOURCE_DIR}/include/version.h.in
#     ${CMAKE_CURRENT_BINARY_DIR}/include/version.h
# )
# 
# # 包含二进制目录
# include_directories(${CMAKE_CURRENT_BINARY_DIR}/include)

# 输出信息
message(STATUS "Toxic-GTK Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "  GTK3 found: ${GTK3_VERSION}")
message(STATUS "  libtoxcore found: (暂未链接)")
message(STATUS "  JSON-GLib: ${JSONGLIB_FOUND}")
message(STATUS "  libconfig: ${LIBCONFIG_FOUND}")
message(STATUS "  libcurl: ${LIBCURL_FOUND}")
message(STATUS "  Build tests: ${BUILD_TESTS}")