if(0)
include(QtUtils.cmake)
msvc_registry_search()
if(Qt5_DIR)
    find_qt5(Core Widgets)
    #set(CMAKE_AUTOMOC ON)
    add_library(QtLoader MODULE QtLoader.cpp)
    #qt5_wrap_cpp(MOC_SOURCES QtLoader.h)
    #target_sources(QtLoader PRIVATE ${MOC_SOURCES})
    target_link_libraries(QtLoader Qt5::Widgets Qt5::Core)
    set_target_properties(QtLoader PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/plugin${bitappendix}")
endif()
endif()

include(QtUtils.cmake)

# Needed to include custom Qt 5 folder containing Qt5Config.cmake
# TODO: Need to change with 32 bit version of Qt kits for building with 32 instead of 64 since some VNs can only be hooked to 32 bit
set(Qt5_DIR "C:/Qt/Qt5.13.2/5.13.2/msvc2017_64/lib/cmake/Qt5")

if(NOT DEFINED USESYSQTPATH)
msvc_registry_search()
endif()

find_qt5(Core Widgets WebSockets)
add_subdirectory(extensions)
