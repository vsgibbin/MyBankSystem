enable_testing()
include(CTest)

include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.4.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(bank_tests 
  test_account.cpp
  test_bank_service.cpp
)

target_link_libraries(bank_tests PRIVATE 
    Catch2::Catch2WithMain
    bank_lib
)

include(Catch)
catch_discover_tests(bank_tests)