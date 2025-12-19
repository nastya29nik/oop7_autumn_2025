cmake_minimum_required(VERSION 3.10)
project(Dungeon)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-fcoroutines)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=leak")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=leak")

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(include)

add_library(dungeon_lib src/npc.cpp src/slave_trader.cpp src/squirrel.cpp src/knight.cpp src/factory.cpp src/fight.cpp src/observer.cpp src/queue.cpp)

add_executable(main main.cpp)
target_link_libraries(main dungeon_lib)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests dungeon_lib gtest_main)
add_test(NAME tests COMMAND tests)