add_library(bank_lib STATIC
    account.cpp
    bank_service.cpp
)

target_include_directories(bank_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(bank_lib PUBLIC nlohmann_json::nlohmann_json)

target_compile_definitions(bank_lib PRIVATE PROJECT_ROOT_DIR=\"${PROJECT_SOURCE_DIR}\")

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(bank_lib PRIVATE SYSTEM_DEBUG_MODE)
endif()