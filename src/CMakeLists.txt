add_executable(
   ${PROJECT_NAME}
   main.cpp
) 

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_link_libraries(${PROJECT_NAME} PRIVATE ng)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE ole32 PortableDeviceGuids)
endif()
