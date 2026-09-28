add_executable (Sandbox

 "Include/System/MainSystem.h"
 "Include/System/FirstSceneSystem.h"
 "Include/System/SecondSceneSystem.h"

 "Source/Sandbox.cpp"
 "Source/System/MainSystem.cpp"
 "Source/System/FirstSceneSystem.cpp"
 "Source/System/SecondSceneSystem.cpp"
)

target_include_directories(Sandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_link_libraries(Sandbox PRIVATE Engine)
gce_enable_strict_warnings(Sandbox)
