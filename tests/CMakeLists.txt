message(WARNING "Tests in plans")

add_executable(test_sorts test_sorts.cpp)
target_link_libraries(test_sorts PRIVATE Model Sorts)

add_test(NAME "Test sorting algorithms" COMMAND $<TARGET_FILE:test_sorts>)
