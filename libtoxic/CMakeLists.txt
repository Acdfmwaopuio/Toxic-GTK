# libtoxic CMake 构建配置
# 版本：0.1.0

cmake_minimum_required(VERSION 3.10)
project(libtoxic VERSION 0.1.0 LANGUAGES C)

# C 标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# 编译选项
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")

# 查找依赖
find_package(PkgConfig REQUIRED)

# toxcore
pkg_check_modules(TOXCORE REQUIRED toxcore)

# 可选依赖
pkg_check_modules(CURL libcurl)
pkg_check_modules(CONFIG libconfig)

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${TOXCORE_INCLUDE_DIRS}
)

# 链接目录
link_directories(
    ${TOXCORE_LIBRARY_DIRS}
)

# === 源文件 ===

# 核心模块
set(CORE_SOURCES
    src/core/instance.c
    src/core/tox_wrapper.c
    src/core/callbacks.c
)

# 配置模块
set(CONFIG_SOURCES
    src/config/config.c
    src/utils/paths.c
)

# 好友模块
set(FRIENDS_SOURCES
    src/friends/friendlist.c
)

# 消息模块
set(MESSAGE_SOURCES
    src/message/message_queue.c
)

# 文件传输模块
set(FILE_SOURCES
    src/file/file_transfer.c
)

# 群组聊天模块
set(GROUP_SOURCES
    src/group/group_chat.c
)

# 工具模块
set(UTILS_SOURCES
    src/utils/misc_tools.c
    src/utils/version.c
)

# 所有源文件
set(LIBTOXIC_SOURCES
    ${CORE_SOURCES}
    ${CONFIG_SOURCES}
    ${FRIENDS_SOURCES}
    ${MESSAGE_SOURCES}
    ${FILE_SOURCES}
    ${GROUP_SOURCES}
    ${UTILS_SOURCES}
)

# === 创建库 ===

# 共享库
add_library(toxic SHARED ${LIBTOXIC_SOURCES})
set_target_properties(toxic PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    OUTPUT_NAME toxic
)

target_include_directories(toxic PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(toxic
    ${TOXCORE_LIBRARIES}
    pthread
    m
)

# 静态库（可选）
add_library(toxic-static STATIC ${LIBTOXIC_SOURCES})
set_target_properties(toxic-static PROPERTIES
    OUTPUT_NAME toxic-static
)
target_include_directories(toxic-static PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(toxic-static
    ${TOXCORE_LIBRARIES}
    pthread
    m
)

# === 测试 ===

enable_testing()

# 工具函数测试
add_executable(test_utils tests/test_utils.c)
target_link_libraries(test_utils toxic)
add_test(NAME test_utils COMMAND test_utils)

# 综合测试
add_executable(test_all tests/test_all.c)
target_link_libraries(test_all toxic)
add_test(NAME test_all COMMAND test_all)

# === 示例 ===

# 基础示例
add_executable(basic_client examples/basic_client.c)
target_link_libraries(basic_client toxic)

# 实例测试
add_executable(test_instance examples/test_instance.c)
target_link_libraries(test_instance toxic)

# === 安装 ===

include(GNUInstallDirs)

# 安装库
install(TARGETS toxic toxic-static
    EXPORT libtoxic-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# 安装头文件
install(DIRECTORY include/libtoxic/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/libtoxic
    FILES_MATCHING PATTERN "*.h"
)

# 安装 CMake 配置
include(CMakePackageConfigHelpers)

install(EXPORT libtoxic-targets
    FILE libtoxic-targets.cmake
    NAMESPACE libtoxic::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libtoxic
)

# 创建配置文件
configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/libtoxic-config.cmake.in
    ${CMAKE_BINARY_DIR}/libtoxic-config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libtoxic
)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/libtoxic-config-version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_BINARY_DIR}/libtoxic-config.cmake
    ${CMAKE_BINARY_DIR}/libtoxic-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libtoxic
)

# pkg-config 文件
configure_file(
    ${CMAKE_SOURCE_DIR}/libtoxic.pc.in
    ${CMAKE_BINARY_DIR}/libtoxic.pc
    @ONLY
)

install(FILES ${CMAKE_BINARY_DIR}/libtoxic.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

# === 摘要 ===

message(STATUS "")
message(STATUS "=== libtoxic 配置摘要 ===")
message(STATUS "版本：${PROJECT_VERSION}")
message(STATUS "安装前缀：${CMAKE_INSTALL_PREFIX}")
message(STATUS "toxcore: ${TOXCORE_VERSION}")
message(STATUS "构建类型：${CMAKE_BUILD_TYPE}")
message(STATUS "")
