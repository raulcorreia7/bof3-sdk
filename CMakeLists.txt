cmake_minimum_required(VERSION 3.24)
project(Sdk VERSION 0.1.0 LANGUAGES C CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(NOT TARGET core::core)
    find_package(Core CONFIG REQUIRED)
endif()

add_library(sdk INTERFACE)
add_library(sdk::sdk ALIAS sdk)
target_include_directories(sdk INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(sdk INTERFACE core::core)

install(TARGETS sdk EXPORT SdkTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT SdkTargets
    FILE SdkTargets.cmake
    NAMESPACE sdk::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Sdk)
configure_package_config_file(
    cmake/SdkConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/SdkConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Sdk)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/SdkConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/SdkConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/SdkConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Sdk)

include(CTest)

if(BUILD_TESTING)
    add_executable(sdk_abi_facade_test tests/abi_facade_test.cpp)
    target_link_libraries(sdk_abi_facade_test PRIVATE sdk::sdk)
    target_compile_features(sdk_abi_facade_test PRIVATE cxx_std_23)
    target_compile_options(sdk_abi_facade_test PRIVATE -Wall -Wextra -Werror -UNDEBUG)
    add_test(NAME sdk_abi_facade_test COMMAND sdk_abi_facade_test)
endif()
