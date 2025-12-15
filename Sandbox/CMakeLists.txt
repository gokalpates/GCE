add_executable (Sandbox

 "Include/System/MainSystem.h"
 "Include/System/SceneSystem.h"

 "Source/Sandbox.cpp"
 "Source/System/MainSystem.cpp"
 "Source/System/SceneSystem.cpp"
)

target_include_directories(Sandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_link_libraries(Sandbox PRIVATE Engine)