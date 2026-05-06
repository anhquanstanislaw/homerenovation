cmake_minimum_required(VERSION 3.16)
project(home_renovation_system)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- core sources (one library so both main and tests can link) -----------
set(CORE_SOURCES
    src/utils/IdGenerator.cpp
    src/contractor/ContractorManager.cpp
    src/task/TaskManager.cpp
    src/project/ProjectManager.cpp
    src/company/RenovationCompany.cpp
)

add_library(renovation_core STATIC ${CORE_SOURCES})
target_include_directories(renovation_core PUBLIC src)

# ---- demo executable ------------------------------------------------------
add_executable(renovation_demo src/main.cpp)
target_link_libraries(renovation_demo PRIVATE renovation_core)

# ---- tests (optional) -------
option(RENOVATION_BUILD_TESTS "Build unit tests" ON)

if(RENOVATION_BUILD_TESTS)
    enable_testing()
    file(GLOB TEST_SOURCES "test/*Test.cpp")
    add_executable(renovation_tests test/test_main.cpp ${TEST_SOURCES})
    target_include_directories(renovation_tests PRIVATE test)
    target_link_libraries(renovation_tests PRIVATE renovation_core)
    add_test(NAME renovation_tests COMMAND renovation_tests)
endif()
