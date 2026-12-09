cmake_minimum_required(VERSION 3.20)

project(DeliveryManagement VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# FLTK is downloaded and built automatically on the first CMake configure.
# The pinned release archive avoids requiring Git on the user's computer.
include(FetchContent)
set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "Do not build FLTK examples" FORCE)
set(FLTK_BUILD_TEST OFF CACHE BOOL "Do not build FLTK tests" FORCE)
set(FLTK_BUILD_FLUID OFF CACHE BOOL "Do not build the FLTK UI designer" FORCE)
set(FLTK_BUILD_FLTK_OPTIONS OFF CACHE BOOL "Do not build the FLTK options editor" FORCE)

FetchContent_Declare(
    fltk
    URL https://github.com/fltk/fltk/releases/download/release-1.4.5/fltk-1.4.5-source.tar.gz
    URL_HASH MD5=8308c6bb9ebc8580807a3834be4fcf54
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(fltk)

add_executable(DeliveryManagement WIN32
    src/main.cpp
    src/model/order.cpp
    src/model/courier.cpp
    src/model/delivery_system.cpp
    src/ui/main_window.cpp
)

target_include_directories(DeliveryManagement PRIVATE src)
target_link_libraries(DeliveryManagement PRIVATE fltk::fltk)

if(MINGW)
    target_link_options(DeliveryManagement PRIVATE -static-libgcc -static-libstdc++)
endif()

# Doxygen is optional. If installed, build the documentation with:
# cmake --build build --target project_docs
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(project_docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating project documentation with Doxygen"
        VERBATIM
    )
endif()
