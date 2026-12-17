cmake_minimum_required(VERSION 3.20)

project(DeliveryManagement VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Настройки FLTK
set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "Do not build FLTK examples" FORCE)
set(FLTK_BUILD_TEST OFF CACHE BOOL "Do not build FLTK tests" FORCE)
set(FLTK_BUILD_FLUID OFF CACHE BOOL "Do not build FLTK fluid" FORCE)
set(FLTK_BUILD_FLTK_OPTIONS OFF CACHE BOOL "Do not build FLTK options" FORCE)

# Сертификаты для загрузки зависимостей
if(WIN32)
    set(CMAKE_TLS_CAINFO "C:/mingw64/etc/ssl/cacert.pem")
endif()

# Подключение FLTK
FetchContent_Declare(
    fltk
    URL https://github.com/fltk/fltk/releases/download/release-1.4.5/fltk-1.4.5-source.tar.gz
    URL_HASH MD5=8308c6bb9ebc8580807a3834be4fcf54
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(fltk)

# Основное приложение
add_executable(DeliveryManagement WIN32
    src/main.cpp
    src/model/order.cpp
    src/model/courier.cpp
    src/model/delivery_system.cpp
    src/model/storage.cpp
    src/ui/main_window.cpp
)

set_target_properties(DeliveryManagement PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

target_include_directories(DeliveryManagement PRIVATE src)
file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}/data" DELIVERY_DATA_DIRECTORY_PATH)
file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}/data/demo_data.txt" DELIVERY_DEMO_DATA_FILE_PATH)
target_compile_definitions(DeliveryManagement PRIVATE
    DELIVERY_DATA_DIRECTORY=\"${DELIVERY_DATA_DIRECTORY_PATH}\"
    DELIVERY_DEMO_DATA_FILE=\"${DELIVERY_DEMO_DATA_FILE_PATH}\"
)

target_link_libraries(DeliveryManagement PRIVATE fltk::fltk)

if(MINGW)
    target_link_options(DeliveryManagement PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

# Подключение GoogleTest
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

# Включение тестирования
enable_testing()

# Исполняемый файл тестов
add_executable(DeliveryManagementTests
    tests/test_delivery_management.cpp
    src/model/order.cpp
    src/model/courier.cpp
    src/model/delivery_system.cpp
    src/model/storage.cpp
)

target_include_directories(DeliveryManagementTests PRIVATE src)
target_compile_definitions(DeliveryManagementTests PRIVATE
    DELIVERY_DATA_DIRECTORY=\"${DELIVERY_DATA_DIRECTORY_PATH}\"
    DELIVERY_DEMO_DATA_FILE=\"${DELIVERY_DEMO_DATA_FILE_PATH}\"
)

target_link_libraries(DeliveryManagementTests PRIVATE
    GTest::gtest_main
)

# Автоматическое обнаружение тестов
include(GoogleTest)
gtest_discover_tests(DeliveryManagementTests)

# Документация Doxygen (необязательно)
find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    add_custom_target(project_docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating project documentation with Doxygen"
        VERBATIM
    )
endif()
