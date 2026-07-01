add_library(ng STATIC)

target_sources(ng PRIVATE
   src/input/manager/input_manager.cpp
   src/input/factory/input_factory.cpp
)

if(WIN32)
   target_sources(ng PRIVATE
      src/input/platform/windows/windows_input_factory.cpp
      src/input/platform/windows/windows_keyboard.cpp
      src/input/platform/windows/windows_mouse.cpp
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

if(UNIX)
   find_package(X11 REQUIRED)
   target_link_libraries(ng PUBLIC X11::X11)
endif()
