add_executable (Sandbox

 "Include/System/MainSystem.h"

 "Source/Sandbox.cpp"
 "Source/System/MainSystem.cpp"

)

target_include_directories(Sandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_link_libraries(Sandbox PRIVATE Engine)