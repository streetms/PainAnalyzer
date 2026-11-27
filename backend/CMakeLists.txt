cmake_minimum_required(VERSION 3.25)
project(PainAnalyzerServer)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        cpp-http
        GIT_REPOSITORY https://github.com/streetms/cpp-http.git
        GIT_TAG main
)

FetchContent_MakeAvailable(cpp-http)
find_package(cpppg CONFIG REQUIRED)
# Основная библиотека (вся бизнес-логика, DAL и т.д.)
add_subdirectory(src)
#
# Тесты
enable_testing()
add_subdirectory(tests)
