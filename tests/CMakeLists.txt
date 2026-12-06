find_package(SFML 3 REQUIRED COMPONENTS Graphics)
find_package(Threads REQUIRED)

find_package(GTest QUIET)
if (NOT GTest_FOUND)
	include(FetchContent)

	FetchContent_Declare(
		googletest
		URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
		URL_HASH
			SHA256=1f357c27ca988c3f7c6b4bf68a9395005ac6761f034046e9dde0896e3aba00e4
		DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	)
	set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
	set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

	FetchContent_MakeAvailable(googletest)
endif()
message(STATUS "GTest version: ${GTest_VERSION}")

add_executable(test_args test_args.cpp)
target_link_libraries(test_args
	PRIVATE Includes Args GTest::gtest_main)

add_executable(test_usage test_usage.cpp)
target_link_libraries(test_usage
	PRIVATE Args GTest::gtest_main)

add_executable(test_model test_model.cpp)
target_link_libraries(test_model
	PRIVATE Includes Model GTest::gtest_main)

add_executable(test_sync test_sync.cpp)
target_link_libraries(test_sync
	PRIVATE Includes Model Exceptions GTest::gtest_main Threads::Threads)

add_executable(test_factory test_factory.cpp)
target_link_libraries(test_factory
	PRIVATE Sorts GTest::gtest_main)

add_executable(test_sorts test_sorts.cpp)
target_link_libraries(test_sorts
	PRIVATE Model Sorts GTest::gtest_main)

add_executable(test_visual test_visual.cpp)
target_link_libraries(test_visual
	PRIVATE Includes Model Visual SFML::Graphics GTest::gtest_main)

add_executable(test_app test_app.cpp)
target_link_libraries(test_app
	PRIVATE App GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_args)
gtest_discover_tests(test_usage)
gtest_discover_tests(test_model)
gtest_discover_tests(test_sync)
gtest_discover_tests(test_factory)
gtest_discover_tests(test_sorts)
gtest_discover_tests(test_visual)
gtest_discover_tests(test_app)
