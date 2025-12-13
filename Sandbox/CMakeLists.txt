add_executable (Sandbox

 "Include/System/Application/TestApplication.h"
 "Include/System/Scene/TestScene.h"

 "Source/Sandbox.cpp"
 "Source/System/Application/TestApplication.cpp"
 "Source/System/Scene/TestScene.cpp"

)

target_include_directories(Sandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_link_libraries(Sandbox PRIVATE Engine)