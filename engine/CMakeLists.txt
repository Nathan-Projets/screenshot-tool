add_library(ng STATIC)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

target_sources(ng PRIVATE
   src/input/manager/input_manager.cpp
   src/factory/input_factory.cpp
   src/graphics/display.cpp
)

if(WIN32)
   target_sources(ng PRIVATE
      src/input/platform/windows/windows_input_factory.cpp
      src/input/platform/windows/windows_keyboard.cpp
      src/input/platform/windows/windows_mouse.cpp
      src/graphics/platform/windows/windows_screen.cpp
   )
elseif(UNIX)
   target_sources(ng PRIVATE
      src/input/platform/linux/linux_input_factory.cpp
      src/input/platform/linux/linux_keyboard.cpp
      src/input/platform/linux/linux_mouse.cpp
   )
endif()

target_include_directories(ng PUBLIC 
   ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(SDL3 REQUIRED)
target_link_libraries(ng PUBLIC SDL3::SDL3)

if(UNIX)
   find_package(X11 REQUIRED)
   target_link_libraries(ng PUBLIC X11::X11)
endif()
