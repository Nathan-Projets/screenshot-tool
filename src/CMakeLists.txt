find_package(SDL3)

add_executable(
   ${PROJECT_NAME}
   main.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_link_libraries(${PROJECT_NAME} PRIVATE ng SDL3::SDL3)