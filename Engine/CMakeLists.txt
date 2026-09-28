# Linking type.
set(BUILD_SHARED_LIBS OFF)

add_library (Engine
 # Core
 "Include/Core/gceServices.h"
 "Include/Core/gceLoggerService.h"
 "Include/Core/gceWindowService.h"
 "Include/Core/gceInputService.h"
 "Include/Core/gceException.h"
 "Include/Core/gceCpuBufferView.h"
 "Include/Core/gceResourceManagerService.h"
 "Include/Core/gceCpuImage.h"
 "Include/Core/gceStopwatch.h"
 "Include/Core/gceStatisticsService.h"
 "Include/Core/gceISystem.h"
 "Include/Core/gceCameraService.h"
 "Include/Core/gceTextFile.h"
 "Include/Core/gceBinaryFile.h"
 "Include/Core/gceCpuMesh.h"
 "Include/Core/gceCoreUtilities.h"
 "Include/Core/gceApplication.h"
 "Include/Core/gceEntryPoint.h"
 "Include/Core/gceMaterial.h"
 "Include/Core/gceMaterialKeys.h"
 "Include/Core/gceDialogService.h"
 "Include/Core/gceServiceConfiguration.h"
 "Include/Core/gceCommandLineArgumentParser.h"
 "Include/Core/gcePathService.h"
 "Include/Core/gceResource.h"
 "Include/Core/gceResourceReference.h"
 "Include/Core/gceStateService.h"
 "Include/Core/gceStateType.h"
 "Include/Core/gceStateKeys.h"
 "Include/Core/gceSystemService.h"
 "Include/Core/gceSimulationState.h"
 "Include/Core/gceSimulationStateService.h"
 "Include/Core/gceBuildType.h"
 "Include/Core/gceEventService.h"
 "Include/Core/gcePixelFormat.h"
 "Include/Core/gceSystemEntry.h"

 "Source/Core/gceServices.cpp" 
 "Source/Core/gceLoggerService.cpp"
 "Source/Core/gceWindowService.cpp"
 "Source/Core/gceInputService.cpp"
 "Source/Core/gceException.cpp"
 "Source/Core/gceResourceManagerService.cpp"
 "Source/Core/gceCpuImage.cpp"
 "Source/Core/gceStopwatch.cpp"
 "Source/Core/gceStatisticsService.cpp"
 "Source/Core/gceCameraService.cpp"
 "Source/Core/gceTextFile.cpp"
 "Source/Core/gceBinaryFile.cpp"
 "Source/Core/gceCpuMesh.cpp"
 "Source/Core/gceApplication.cpp"
 "Source/Core/gceMaterial.cpp"
 "Source/Core/gceDialogService.cpp"
 "Source/Core/gceServiceConfiguration.cpp"
 "Source/Core/gceCommandLineArgumentParser.cpp"
 "Source/Core/gcePathService.cpp"
 "Source/Core/gceResourceReference.cpp"
 "Source/Core/gceStateService.cpp"
 "Source/Core/gceSystemService.cpp"
 "Source/Core/gceSimulationStateService.cpp"
 "Source/Core/gceEventService.cpp"

 # Feature
 "Include/Feature/Camera/EditorCamera.h"

 "Source/Feature/Camera/EditorCamera.cpp"

 # Graphics
 "Include/Graphics/gceGraphicsService.h"
 "Include/Graphics/gceGpuImage.h"
 "Include/Graphics/gceGraphicsPipelineBuilder.h"
 "Include/Graphics/gceGpuBuffer.h"
 "Include/Graphics/gceBindlessHandle.h"
 "Include/Graphics/gceDescriptorIndexManager.h"
 "Include/Graphics/gceNGpuBuffer.h"
 "Include/Graphics/gceNGpuImage.h"
 "Include/Graphics/gceGpuMesh.h"
 "Include/Graphics/gceGpuDeletionQueue.h"
 "Include/Graphics/gceDebugDrawService.h"
 "Include/Graphics/gceShaderService.h"
 "Include/Graphics/gceShaderStage.h"
 "Include/Graphics/gceShaderLanguage.h"
 "Include/Graphics/gceShaderCompileOptions.h"

 "Source/Graphics/gceGraphicsService.cpp"
 "Source/Graphics/gceGpuImage.cpp"
 "Source/Graphics/gceGraphicsPipelineBuilder.cpp"
 "Source/Graphics/gceGpuBuffer.cpp"
 "Source/Graphics/gceDescriptorIndexManager.cpp"
 "Source/Graphics/gceNGpuBuffer.cpp"
 "Source/Graphics/gceNGpuImage.cpp"
 "Source/Graphics/gceGpuMesh.cpp"
 "Source/Graphics/gceGpuDeletionQueue.cpp"
 "Source/Graphics/gceDebugDrawService.cpp"
 "Source/Graphics/gceShaderService.cpp"

 # GUI
 "Include/GUI/gceGUIService.h"
 "Include/GUI/gceGUIUtilities.h"

 "Source/GUI/gceGUIService.cpp"
 "Source/GUI/gceGUIUtilities.cpp"

 # Renderer
 "Include/Rendering/gceIRenderer.h"
 "Include/Rendering/gceNullRenderer.h"
 "Include/Rendering/gceDefaultRenderer.h"
 "Include/Rendering/gceShadingModel.h"
 "Include/Rendering/gceRenderingUtilities.h"
 "Include/Rendering/Pipeline/gceUnlitTexturedPipeline.h"
 "Include/Rendering/Pipeline/gceUnlitColoredPipeline.h"
 "Include/Rendering/Pipeline/gceMousePickingPipeline.h"

 "Source/Rendering/gceNullRenderer.cpp"
 "Source/Rendering/gceDefaultRenderer.cpp"
 "Source/Rendering/Pipeline/gceUnlitTexturedPipeline.cpp"
 "Source/Rendering/Pipeline/gceUnlitColoredPipeline.cpp"
 "Source/Rendering/Pipeline/gceMousePickingPipeline.cpp"

 # Scene
 "Include/Scene/gceScene.h"
 "Include/Scene/gceSceneService.h"
 "Include/Scene/gceSceneUtilities.h"
 "Include/Scene/gceAssetLoadMode.h"
 "Include/Scene/gceAssetImporterService.h"
 "Include/Scene/gceSceneSerializer.h"
 "Include/Scene/gceComponentSerializer.h"
 "Include/Scene/Component/gceIdentifierComponent.h"
 "Include/Scene/Component/gceTransformComponent.h"
 "Include/Scene/Component/gceEditorSelectedEntityTag.h"
 "Include/Scene/Component/gceMeshComponent.h"
 "Include/Scene/Component/gceHierarchyComponent.h"
 "Include/Scene/Component/gceLocalTransformDirtyTag.h"
 "Include/Scene/Component/gceGlobalTransformDirtyTag.h"
 "Include/Scene/Component/gceMaterialComponent.h"
 "Include/Scene/Component/gceRendererComponent.h"
 "Include/Scene/Component/gceViewRelativeTransformComponent.h"

 "Source/Scene/gceScene.cpp"
 "Source/Scene/gceSceneService.cpp"
 "Source/Scene/gceAssetImporterService.cpp"
 "Source/Scene/gceSceneSerializer.cpp"

 # System
 "Include/System/Common/gceTransformSystem.h"
 "Include/System/Common/gceDefaultResourceLoaderSystem.h"
 "Include/System/Common/gceSimulationControllerSystem.h"
 "Include/System/Common/gceViewRelativeTransformSystem.h"
 "Include/System/Common/gceSimulationExitSystem.h"
 "Include/System/Editor/gceEditorMousePicking.h"
 "Include/System/Editor/gceEditorHierarchyPanel.h"
 "Include/System/Editor/gceEditorDemoWindow.h"
 "Include/System/Editor/gceEditorComponentInspectorPanel.h"
 "Include/System/Editor/gceEditorCameraSystem.h"
 "Include/System/Editor/gceEditorStatisticsPanel.h"
 "Include/System/Editor/gceEditorGizmo.h"
 "Include/System/Editor/gceEditorMainMenuBar.h"
 "Include/System/Editor/gceEditorDockSpace.h"
 "Include/System/Editor/gceEditorStateInspectorPanel.h"

 "Source/System/Common/gceTransformSystem.cpp"
 "Source/System/Common/gceDefaultResourceLoaderSystem.cpp"
 "Source/System/Common/gceSimulationControllerSystem.cpp"
 "Source/System/Common/gceViewRelativeTransformSystem.cpp"
 "Source/System/Common/gceSimulationExitSystem.cpp"
 "Source/System/Editor/gceEditorMousePicking.cpp"
 "Source/System/Editor/gceEditorHierarchyPanel.cpp"
 "Source/System/Editor/gceEditorDemoWindow.cpp"
 "Source/System/Editor/gceEditorComponentInspectorPanel.cpp"
 "Source/System/Editor/gceEditorCameraSystem.cpp"
 "Source/System/Editor/gceEditorStatisticsPanel.cpp"
 "Source/System/Editor/gceEditorGizmo.cpp"
 "Source/System/Editor/gceEditorMainMenuBar.cpp"
 "Source/System/Editor/gceEditorDockSpace.cpp"
 "Source/System/Editor/gceEditorStateInspectorPanel.cpp"

)

# C++ standard
target_compile_features(Engine PUBLIC cxx_std_20)

# Warning levels
# Strict warnings, treated as errors, for first-party targets only. Applied PRIVATE so they never leak into
# third-party targets or into consumers of Engine; clients call this on their own targets to opt in.
# Pass --compile-no-warning-as-error to cmake to temporarily downgrade errors back to warnings.
function(gce_enable_strict_warnings target)
	if (MSVC)
		target_compile_options(${target} PRIVATE /W4 /permissive-)
	else ()
		target_compile_options(${target} PRIVATE
			-Wall
			-Wextra
			-Wpedantic
			-Wshadow
			-Wconversion
			-Wsign-conversion
			-Wdouble-promotion
			-Wold-style-cast
			-Wcast-align
			-Wcast-qual
			-Wnon-virtual-dtor
			-Woverloaded-virtual
			-Wnull-dereference
			-Wformat=2
			-Wimplicit-fallthrough
			-Wmisleading-indentation
			-Wundef
		)
		if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
			target_compile_options(${target} PRIVATE
				-Wduplicated-cond
				-Wduplicated-branches
				-Wlogical-op
				-Wuseless-cast
			)
		endif ()
	endif ()
	set_target_properties(${target} PROPERTIES COMPILE_WARNING_AS_ERROR ON)
endfunction()

gce_enable_strict_warnings(Engine)

# Include directories
target_include_directories (Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

# Build type detection
if (NOT CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT CMAKE_BUILD_TYPE STREQUAL "Release")
	message (FATAL_ERROR "GCE: Build type unknown.")
endif ()

target_compile_definitions(Engine PUBLIC
	GCE_BUILD_TYPE_DEBUG=$<IF:$<CONFIG:Debug>,1,0>
	GCE_BUILD_TYPE_RELEASE=$<IF:$<CONFIG:Release>,1,0>
	GCE_BUILD_TYPE_UNKNOWN=0
)

# Third party options
target_compile_definitions(Engine PUBLIC GLM_FORCE_RADIANS GLM_DEPTH_ZERO_TO_ONE)

# Third party
add_subdirectory("ThirdParty/sdl" SYSTEM)
target_link_libraries(Engine PUBLIC SDL3::SDL3)

add_subdirectory("ThirdParty/glm" SYSTEM)
target_link_libraries(Engine PUBLIC glm::glm)

add_subdirectory("ThirdParty/volk" SYSTEM)
target_link_libraries(Engine PUBLIC volk::volk)

add_subdirectory("ThirdParty/vma-wrapper" SYSTEM)
target_link_libraries(Engine PUBLIC vma-wrapper)

add_subdirectory("ThirdParty/glslang" SYSTEM)
target_link_libraries(Engine PUBLIC glslang::glslang glslang::SPIRV)

add_subdirectory("ThirdParty/stb" SYSTEM)
target_link_libraries(Engine PUBLIC stb)

add_subdirectory("ThirdParty/imgui" SYSTEM)
target_link_libraries(Engine PUBLIC imgui)

add_subdirectory("ThirdParty/entt" SYSTEM)
target_link_libraries(Engine PUBLIC EnTT::EnTT)

add_subdirectory("ThirdParty/im3d" SYSTEM)
target_link_libraries(Engine PUBLIC im3d)

add_subdirectory("ThirdParty/assimp" SYSTEM)
target_link_libraries(Engine PUBLIC assimp::assimp)

add_subdirectory("ThirdParty/nlohmann" SYSTEM)
target_link_libraries(Engine PUBLIC nlohmann_json)

add_subdirectory("ThirdParty/cli11" SYSTEM)
target_link_libraries(Engine PUBLIC CLI11::CLI11)