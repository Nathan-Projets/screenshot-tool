add_library(ng STATIC)

target_sources(ng PRIVATE
   src/input/manager/input_manager.cpp

   src/input/platform/windows/windows_backend.cpp
   src/input/platform/windows/windows_backend_factory.cpp
   src/input/platform/windows/windows_keyboard.cpp
   src/input/platform/windows/windows_mouse.cpp
)

target_include_directories(ng PUBLIC 
   ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ng PUBLIC
   
)