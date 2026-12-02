message(WARNING "Tests in plans")

include(FetchContent)

FetchContent_Declare(
	googletest
	URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(test_sorts test_sorts.cpp)
target_link_libraries(test_sorts PRIVATE Model Sorts GTest::gtest_main)

add_test(NAME "Test sorting algorithms" COMMAND $<TARGET_FILE:test_sorts>)

add_executable(test_args test_args.cpp)
target_link_libraries(test_args PRIVATE Includes Args GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_args)
