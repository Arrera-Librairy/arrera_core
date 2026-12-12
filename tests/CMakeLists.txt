find_package(Qt6 REQUIRED COMPONENTS Test)

qt_add_executable(tst_version tst_version.cpp)
target_link_libraries(tst_version PRIVATE Arrera::Core Qt::Test)
target_compile_definitions(tst_version PRIVATE EXPECTED_VERSION="${PROJECT_VERSION}")
add_test(NAME tst_version COMMAND tst_version)
