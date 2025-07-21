add_executable (Sandbox

 "Include/System/Test.h"
 
 "Source/Sandbox.cpp"
 "Source/System/Test.cpp"

)

target_include_directories(Sandbox PRIVATE ${CMAKE_SOURCE_DIR}/Sandbox/Include)
target_link_libraries(Sandbox PRIVATE Engine)