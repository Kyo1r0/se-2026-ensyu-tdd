cmake_minimum_required(VERSION 3.14)
project(SegTree CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GoogleTest を GitHub から取得する
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(SegTree-test SegTree-test.cpp)
target_link_libraries(SegTree-test GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(SegTree-test)


# Windows (MSVC) 用の設定
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # ランタイムの不一致によるリンクエラーを防ぐ
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")  # 日本語コメントの文字化け・警告を防ぐ