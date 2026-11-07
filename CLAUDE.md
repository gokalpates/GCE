# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

GCE is a C++20 Vulkan 1.3 game engine with an EnTT-based ECS and a built-in ImGui/im3d editor, split into two CMake targets:

- **`Engine/`** — static library (`Engine`). All reusable engine code, under the `gce::` namespace. Headers in `Engine/Include/`, sources in `Engine/Source/`, mirrored 1:1 by subdirectory (`Core`, `Graphics`, `GUI`, `Rendering`, `Rendering/Pipeline`, `Scene`, `Scene/Component`, `System/Common`, `System/Editor`, `System/Rendering`, `Feature`).
- **`Sandbox/`** — *one* client executable that links against `Engine`, currently the only one in the repo. It's a reference example of the integration points (`ConfigureCoreServices`/`CreateClientApplication`, `ComposeApplication`, a scene system), not "the app" the engine is built around — see "Multiple client types & client-owned services" below. `Sandbox/EngineAsset/` holds checked-in Shader/Texture assets; `Sandbox/ClientAsset/` is gitignored per-user output (scenes, imported assets, layouts) — don't add engine assets there or checked-in assets to `ClientAsset/`.

Third-party dependencies live as git submodules under `Engine/ThirdParty/` (assimp, entt, glm, glslang, spdlog, volk, nlohmann/json, cli11, portable-file-dialogs, SDL3, imgui, im3d, stb, vma-wrapper — several forked under the `gokalpates` GitHub account to carry engine-specific patches). New source files must be added explicitly to the `add_library`/`add_executable` file list in `Engine/CMakeLists.txt` / `Sandbox/CMakeLists.txt` — there's no globbing.

## Multiple client types & client-owned services

This repo (`Engine` + the `Sandbox` reference client) is only part of the picture. GCE already backs multiple real client projects outside this repo — both a job project and a hobby project on the author's GitHub — and they are not shaped like `Sandbox`. This section is describing an established, in-use pattern from those projects, not a speculative design:

- Don't assume every client wants the editor systems (`System/Editor/*`), a window/swapchain, or even a renderer — rendering is a single render system the client installs with `Application::SetRenderSystem()` (leaving it unset means no rendering), and `Application::ComposeApplication()` is fully overridable per client, precisely so a client can opt out of pieces it doesn't need (e.g. a headless/server-style client would skip all `Idle`-only editor systems and not set a render system).
- Don't harden engine code around assumptions that only hold for `Sandbox` (game-shaped scenes, ImGui panels as the only UI, etc.) — `Sandbox` is a reference/test client shipped in this repo, not a spec for what every GCE client looks like.

**Client services** are how each of those real client projects supplies its own domain-specific subsystems: state that deserves the same treatment `gce::Services` gives engine subsystems (constructed once, injected by reference, long-lived for the app's life) but doesn't belong in the engine itself. A 3D-map-style client, for instance, would have something like a `TileService` owning loaded map tiles, or an `SRTMService` owning elevation-data storage/loading/lifetime — neither is a game-engine concern, and different client projects have different such services suited to their own domain. None of these client-specific services live in this repo (they belong to the client codebases that use GCE, which aren't here) — only the pattern for how they're built is documented here.

Within *this* repo, `gce::Services` (`Core/gceServices.h`) is a **closed, concrete struct** with a fixed, hardcoded list of engine services and no registration/plugin hook for client-defined ones — there is no `ClientServices` class or extension point in the engine codebase. That's fine in practice: a client builds and owns its own parallel container itself, concretely as members of its own `Application` subclass (e.g. `sandbox::Sandbox` in `Sandbox.cpp`, as the in-repo example of the shape) — that subclass already receives `gce::Services&` in its constructor, so client services declared as members there can be constructed depending on engine services, and then threaded by reference into the client's own `ISystem`-derived classes' constructors exactly the way `gce::Application` threads `Services&` into engine systems. If asked to design or wire up a client-specific service, follow the existing service shape (constructor takes the services/state it depends on by reference, `Initialize()`/`Shutdown()` lifecycle methods, injected into systems that need it) rather than inventing a different pattern.

**Client services are also the incubation path for future engine services — promotion, not speculative design.** A concern can start out client-specific (or get reinvented independently per client project) and later turn out to be generic enough that it belongs in `gce::Services` instead — physics simulation is the standing example: it's conceptually an engine concern the same way graphics/scene/input are, but nothing in `Engine/` implements it today. The intended path for something like a `PhysicsService` is: it starts as a client-owned service (per the pattern above) in one or more of those real client projects, and once its scope and API prove reusable rather than tied to one client's quirks, and the implementation has matured (stable API, exercised by real usage, not just "seems generally useful"), *then* it's promoted into the engine: moved into `Engine/Include`/`Engine/Source`, added as a member of `gce::Services` with its own `Initialize()`/`Shutdown()` wired into `Services::Initialize()`/`Shutdown()`, and existing clients switch from owning their own instance to consuming `services.GetPhysicsService()`. Don't add a new service to the engine speculatively because it seems like it "should" be there in general — the criterion is demonstrated reuse and maturity across actual client code, mirrored by the promotion path itself: client service first, engine service only once it's earned it.

**Client-specific third-party dependencies follow the same split.** `Engine/CMakeLists.txt` only pulls in the submodules `Engine/ThirdParty/*` actually needs, and links them `PUBLIC` on the `Engine` target (so every client currently gets them transitively). A dependency that's specific to one client's domain — e.g. a GIS/tile-format or elevation-data library for a 3D-map client, needed only by that client's `TileService`/`SRTMService` — does **not** belong in `Engine/ThirdParty/` or `Engine/CMakeLists.txt`. It should live under that client's own directory (its own `ThirdParty/` + `.gitmodules` entry, mirroring the engine's layout) and be added via `add_subdirectory`/`target_link_libraries` in that *client's own* `CMakeLists.txt` (currently `Sandbox/CMakeLists.txt` for the one client that exists) — the same way `Sandbox/CMakeLists.txt` today only does `target_link_libraries(Sandbox PRIVATE Engine)`. This keeps the engine's dependency surface fixed regardless of which client is being built, and keeps one client's dependencies from leaking into another's build.

## Build

CMake presets (`CMakePresets.json`) define binary/install dirs as `Output/Build/<preset>` / `Output/Install/<preset>`:

```
cmake --preset linux-x64-debug
cmake --build Output/Build/linux-x64-debug
```

Other presets: `linux-x64-release`, `windows-x64-debug`, `windows-x64-release` (Windows: Ninja + MSVC; Linux: Unix Makefiles + GCC). `CMAKE_BUILD_TYPE` is required — `Engine/CMakeLists.txt` fails the configure step (`FATAL_ERROR`) if it isn't `Debug` or `Release`, and defines `GCE_BUILD_TYPE_DEBUG`/`GCE_BUILD_TYPE_RELEASE`/`GCE_BUILD_TYPE_UNKNOWN` accordingly (also exposed as `gce::BuildType::IsDebug`/`IsRelease` in `Core/gceBuildType.h`). The debug launch config (`.vscode/launch.json`) runs `Output/Build/linux-x64-debug/Sandbox/Sandbox` with cwd set to that same directory — the Sandbox binary resolves its project directory relative to cwd (`ConfigureCoreServices` in `Sandbox.cpp` walks up from `current_path()`), so running it from elsewhere breaks asset loading.

There is no test suite in this repository currently.

## Runtime requirements

Needs a GPU/driver supporting Vulkan 1.3 with dynamic rendering and descriptor indexing (update-after-bind, partially-bound, non-uniform indexing for storage/uniform buffers and sampled images) — see "Bindless rendering" below. Debug builds also require the Vulkan validation layers to be installed (`GetRequiredValidationLayers`); instance creation throws if they're requested but unavailable.

## Architecture

### Service locator + application lifecycle

`gce::Services` (`Core/gceServices.h`) is a single struct owning every engine subsystem (graphics, scene, GUI, input, resources, etc.) by value, in a fixed construction order (each service takes the services it depends on by reference in its constructor — reordering members in `Services` can silently break initialization order). It's constructed once in `Core/gceEntryPoint.h`'s `main()`, which every client `.cpp` includes to get its `main`. A client provides two free functions:

- `ConfigureCoreServices(ServiceConfiguration&)` — sets window title/size and `m_ProjectDirectory` before `Services` is constructed. `m_ProjectDirectory` is the sandbox boundary: `PathService::IsInsideProjectDirectory` gates every resource/scene/model load and save, and `ResourceManagerService`/`SceneService` key their maps by path *relative to it*.
- `CreateClientApplication(Services&)` — returns the client's `gce::Application` subclass.

`ServiceConfiguration::m_CoreServiceCommandLineParsing` (default `false`) opts into `CommandLineArgumentParser` overriding title/width/height/path from `--title`/`--width`/`--height`/`--path` via CLI11 — off by default, so a client must flip it on to get CLI overrides.

`Application::ComposeApplication()` is the override point where systems get registered via `AddApplicationSystem(system, executionStates)` and the render system gets installed via `SetRenderSystem(system)` (see `Sandbox/Source/Sandbox.cpp` — a client's override re-declares every engine system it wants, including `SetRenderSystem(std::make_unique<DefaultRenderSystem>(...))`; it isn't additive to a base-class default set, so an override that forgets `SetRenderSystem` renders nothing). `Application::Run()` initializes the render system first, then ends the shader compiling session, then initializes application systems (shutdown is application systems first, render system last), and drives the frame loop:

```
StateService::Commit() → EventService::PollEvents() → GUIService::BeginFrame() → DebugDrawService::BeginFrame()
  → SimulationStateService::Commit() → SystemService::UpdateApplicationSystems()
  → DebugDrawService::EndFrame() → GUIService::EndFrame() → SystemService::UpdateRenderSystem()
```
Note `SimulationStateService::Commit()` (which applies a pending state switch and fires enter/exit hooks) runs *before* systems update for that frame, so a system that schedules a transition this frame only takes effect next frame, and the newly-entered state's systems start updating immediately in the same frame the transition commits.

### SimulationState: how "editor" and "play mode" actually work

`SimulationState` (`Core/gceSimulationState.h`) is a bitmask enum (`Idle`, `Running`, combinable with `|`) — it's generic app-state configuration, not a hardcoded "editor vs. game" concept. Every system is registered with the states it runs in (`SystemService::UpdateApplicationSystems` checks `currentState & system.m_ExecutionStates`). Editor UI systems (dock space, menu bar, hierarchy/inspector panels, gizmo, editor camera, mouse picking) are simply registered `Idle`-only; gameplay-adjacent systems (`TransformSystem`, `ViewRelativeTransformSystem`, resource loading) run in both; `SimulationExitSystem` (ESC key → schedule switch to `Idle`) runs `Running`-only.

The actual editor↔play-mode bridge is `SimulationControllerSystem` (`System/Common/gceSimulationControllerSystem.cpp`), which binds hooks into `SimulationStateService`:
- **Entering `Running`**: saves the current active camera (`SaveContext`, likely the `EditorCamera`) then calls `Initialize()` on the active scene's bound *scene system* (see below).
- **Exiting `Running`**: calls `Shutdown()` on that scene system, then restores the saved camera (`RestoreContext`).
- While `Running`, every frame it calls `Update()` on that same scene system (via `SystemService::GetSceneSystem`), and if the scene service has a pending scene switch it shuts the old scene system down / spins the new one up around the switch.

A "scene system" is gameplay logic scoped to one scene: a client registers named `ISystem`s via `SystemService::AddSceneSystem("Name", ...)` (see `Sandbox`'s `MainSystem`, itself a `runInBoth` application system whose only job is registering scene systems at `Initialize()`), and a `Scene` is bound to one by name via `Scene::SetSystemName()` — settable from the editor's main menu bar combo box, and persisted in the `.scene` JSON as `"SceneSystem"`. This means gameplay code is scene-scoped and swapped by the controller, not by the client's top-level `Application`.

### GpuImage/GpuBuffer vs. NGpuImage/NGpuBuffer

`GpuImage`/`GpuBuffer` (`Graphics/gceGpuImage.h`, `gceGpuBuffer.h`) are single Vulkan resource + `VmaAllocation` + `BindlessHandle` wrappers. `NGpuImage`/`NGpuBuffer` are **not** a newer/alternate version — they're just a fixed-size `std::vector` of the singular type, used wherever a resource needs one instance per frame-in-flight (swapchain images, per-frame attachments, per-frame uniform buffers). `GraphicsService` has parallel `Create*`/`CreateN*` and `Queue*Deletion`/`QueueN*Deletion` APIs — pick based on whether the resource needs per-frame-in-flight duplication, not recency.

### Bindless rendering

There is exactly **one** descriptor set layout / descriptor set for the whole engine (`GraphicsService::m_BindlessDescriptorSetLayout`/`m_BindlessDescriptorSet`, created in `CreateBindlessDescriptorSetLayout`), with three bindings, each a `VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT | PARTIALLY_BOUND_BIT` array of `m_BindlessDescriptorCount` (1000) descriptors:
- binding `0`: `VK_DESCRIPTOR_TYPE_STORAGE_BUFFER`
- binding `1`: `VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER`
- binding `2`: `VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER`

Creating a buffer/image doesn't register it — call `UpdateStorageBufferBindlessDescriptorSet`/`UpdateUniformBufferBindlessDescriptorSet`/`UpdateImageBindlessDescriptorSet` explicitly to allocate a slot (`DescriptorIndexManager`, one per binding type) and get a `BindlessHandle`; that handle is what pipelines push as a `uint32_t` index (see `UnlitTexturedPipeline`'s push constants: model matrix + camera-UBO index + base-color-image index) instead of binding per-draw descriptor sets. All rendering pipeline layouts share this one set at index 0. `RemoveFromBindlessDescriptorSet` is wired into `GpuDeletionQueue` automatically — see below.

### GPU resource destruction is always deferred

`GraphicsService::Queue{Buffer,Image,NBuffer,NImage}Deletion` push into a `GpuDeletionQueue`, which zeroes out the caller's handle immediately, removes the bindless descriptor slot, and defers the actual `vkDestroy*`/`vmaDestroy*` call by `m_DelayAmountInFrames` frames (`ExecuteQueuedDeletionOperations` is called once per frame from `DefaultRenderSystem::Update()`, after present). **Never destroy a `GpuImage`/`GpuBuffer` directly** — an in-flight frame may still reference it. `SetDeletionDelayAmountInFrames` must be called before anything is queued (`DefaultRenderSystem::Initialize()` sets it to `2 * framesInFlightCount`); if it's never set, `GpuDeletionQueue`'s per-item counter starts at 0 and the decrement (`m_FramesRemaining -= 1u` on a `uint32_t`) underflows instead of reaching zero, so queued deletions would never fire — `GraphicsService::ExecuteQueuedDeletionOperations` logs a warning in this case rather than guarding it, so don't rely on a default. Both the delay and the per-frame pump currently live in `DefaultRenderSystem`, so a client with no render system (or its own) must set the delay and call `ExecuteQueuedDeletionOperations` itself.

### Rendering pipeline

Rendering is an ordinary `ISystem` held in a single render-system slot on `SystemService` (`SetRenderSystem`/`InitializeRenderSystem`/`UpdateRenderSystem`/`ShutdownRenderSystem`), installed by the client via `Application::SetRenderSystem()`. There is deliberately no renderer interface: the render system owns the whole frame (fences, acquire, record, submit, present), it isn't filtered by `SimulationState`, and `Run()` always updates it after `GUIService::EndFrame()`/`DebugDrawService::EndFrame()`. Multiple renderers (e.g. offscreen sensor views) are meant to be concrete parts composed *inside* one render system, recorded in producer-before-consumer order, not multiple registered systems. `DefaultRenderSystem` (`System/Rendering/gceDefaultRenderSystem.h`) is the engine's default. Layout rule: render systems (what gets registered) live under `System/Rendering/` alongside the other systems, while the reusable pieces they're composed from (pipelines, shading models, rendering utilities, future renderer parts) live under `Rendering/`. Vulkan setup uses **dynamic rendering** (`vkCmdBeginRendering`/`VkPipelineRenderingCreateInfo`) throughout — there are no `VkRenderPass`/`VkFramebuffer` objects anywhere in the codebase; new draw passes should follow that pattern. `DefaultRenderSystem` runs 3 frames in flight and records one command buffer per frame, in this fixed order every frame (`RecordCommandBuffer`):

1. **Mouse-picking pass** — renders `MeshComponent`+`ViewRelativeTransformComponent` entities into a **1×1** `R32_UINT` target using a `glm::pickMatrix` built from the current mouse position (`MousePickingPipeline::UpdatePickingUniformBuffers`), so only the geometry under the cursor rasterizes into that single texel — this avoids a full-resolution ID buffer + CPU readback. The pixel (the picked `entt::entity`, or `entt::null`) is then copied into a per-frame-in-flight host-visible readback buffer (`MousePickingPipeline::Readback`) and immediately published to `StateService` under `StateKeys::Renderer::MousePickingSelected`.
2. **Forward pass** — `UnlitTexturedPipeline`, `UnlitColoredPipeline`, then `DebugDrawService::Draw` (im3d gizmos/debug shapes), into `R8G8B8A8_UNORM`/`D32_SFLOAT` per-frame-in-flight attachments.
3. **GUI pass** — ImGui drawn on top of the forward-pass color attachment (loaded, not cleared).
4. **Swapchain blit** — the forward-pass color attachment is blitted onto the acquired swapchain image, then presented.
Because the readback buffer for `MousePickingPipeline` is per-frame-in-flight and only safe to read once its frame's fence has signaled, `StateKeys::Renderer::MousePickingSelected` lags real input by up to `framesInFlight` frames — this is how the renderer (which has no ECS/editor dependency) hands a pick result back to `EditorMousePicking` without either depending on the other; `StateService` is the general-purpose decoupling channel for this kind of cross-system signal, not just this one key.

`DefaultRenderSystem`'s per-frame sync: `m_IsFrameDoneFences`/`m_IsImageAcquiredSemaphores` are sized to `framesInFlightCount` and indexed by `m_CurrentFrameIndex`, but `m_IsRenderingDoneSemaphores` is sized to the **swapchain image count** and indexed by the *acquired image index*, not the frame index — a semaphore must not be re-signaled while a previous wait on it (by the presentation engine) may still be pending, which can happen if frame-in-flight count and swapchain image count differ and you index it by frame instead. Treat any change to acquire/submit/present semaphore or fence indexing as high-risk.

`GraphicsService` (`Graphics/gceGraphicsService.h`) owns the Vulkan instance/device/swapchain and is the sole entry point for creating/destroying GPU resources, command buffers, pipelines, and samplers — pipeline classes (`Rendering/Pipeline/*`) never touch Vulkan objects except through it.

### Reverse-Z, infinite far plane

`EditorCamera::UpdateCamera` builds its projection with `glm::infinitePerspective` and then overwrites `[2][2] = 0` / `[3][2] = near` — a reverse-Z, infinite-far-plane projection (no far plane, depth increases toward the camera). This is load-bearing elsewhere: `GraphicsPipelineBuilder`'s default depth-stencil state uses `VK_COMPARE_OP_GREATER`, and every pass that clears depth (`DefaultRenderSystem::BeginForwardPass`/`BeginMousePickingDrawPass`) clears to `0.f`, not `1.f`. Any new pipeline or depth-related code must follow this convention (`GREATER`/`GREATER_OR_EQUAL` compare op, clear depth to `0`) or depth testing will be inverted.

### Large-world precision: double precision + camera-relative rendering

World-space transforms are `glm::dvec3`/`glm::dmat4` (`TransformComponent`), and `ICamera` (`EditorCamera`, and any client camera) exposes position/direction/view/projection as double precision too — this is a deliberate strategy for large worlds where single-precision floats lose precision far from the origin. Before anything reaches the GPU it's converted to camera-relative single precision:
- `ViewRelativeTransformSystem` computes each entity's `TransformComponent::m_GlobalTransform` (double) minus the camera's position, downcasts to `glm::mat4`, and stores it in `ViewRelativeTransformComponent` — this is what `MousePickingPipeline`/`UnlitTexturedPipeline`/`UnlitColoredPipeline` actually push as the model matrix, combined with a camera view matrix that's rotation-only (`ICamera::GetRotationOnlyViewMatrix`, i.e. translation already removed since it's baked into each object's relative position).
- `DebugDrawService` independently subtracts the camera position from every point it's given (`Vertex`, `Draw*`) before handing it to im3d, for the same reason.
When adding new renderable data or debug-draw call sites, follow this pattern rather than uploading raw world-space doubles/floats to the GPU.

### Scene / ECS

`Scene` (`Scene/gceScene.h`) wraps an `entt::registry` and additionally tracks parent/child hierarchy itself (`m_ParentToChildMap`, populated by `RebuildHierarchy()` whenever `IsHierarchyDirty()`) rather than deriving it from the ECS on every traversal. `TransformSystem::Update()` is the one place that rebuilds the hierarchy, then propagates `LocalTransformDirtyTag` → recomputes `m_LocalTransform` → tags the whole subtree `GlobalTransformDirtyTag` (via `DFSTraverse`) → sorts by `HierarchyComponent`/depth so parents are processed before children → recomputes `m_GlobalTransform` top-down. Any code that mutates `TransformComponent` directly (rather than through `Scene::SetEntityTransformDirty`) will not get global-transform propagation.

Standard mesh vertex format is fixed at 32 bytes/vertex: `position(vec3) + normal(vec3) + uv(vec2)` — `AssetImporterService::LoadMeshes` (assimp import) and `DefaultResourceLoaderSystem::CreateCubeMesh` (built-in cube) both produce this layout, and every rendering pipeline's `VkVertexInputAttributeDescription`s assume it. There's currently no mechanism for a different vertex layout.

`SceneService` manages multiple named scenes (keyed by relative path for loaded ones, arbitrary id for new ones) plus one active/pending scene switch (`ScheduleSceneSwitch`/`ShouldSceneChange`/`PerformSceneSwitch`, actually applied by `SimulationControllerSystem`). `AddSceneSwitchHooks(onSceneEnter, onSceneExit)` registers callbacks fired from `PerformSceneSwitch`: exit hooks with the old ID before the switch, enter hooks with the new ID after; empty functions are skipped, there's no removal, and hooks are meant for application systems (scene systems already get `Shutdown`/`Initialize` around a scene change). While `Running`, enter hooks fire before the new scene's resources are loaded (`LoadSceneResources`). Don't register hooks from inside a hook — the hook vectors are iterated directly. Scene persistence (`SceneSerializer`) is JSON, one file per scene, driven by a registry of per-component `ComponentSerializer`s (predicate + serialize + predicate + deserialize closures) keyed by component type name — the engine registers serializers for its own components (`RegisterEngineComponentSerializers`), and a client passes additional ones into `SceneSerializer`'s constructor to make its own custom components round-trip through `.scene` files. (There's no equivalent extensibility for the editor's component inspector — `EditorComponentInspectorPanel` only knows how to render the engine's own components.)

`Resource<T>` (`Core/gceResource.h`) wraps engine data (text/binary files, images, meshes, materials, scenes) with an optional filesystem source path — `IsInternal()`/`IsExternal()` distinguishes runtime-created data from disk-loaded data, used e.g. to decide whether "Save" needs a "Save As" dialog first. `ResourceManagerService` is a flat set of `unordered_map<string, Resource<T>>` per resource kind, keyed by project-relative path (loaded) or an arbitrary name (created); it doesn't dedupe across kinds, and `Get*`/`Has*` overloads differ subtly by whether they take a path or a name — check which one a given resource kind was created with.

### Shader compilation

Shaders are GLSL, compiled to SPIR-V at engine startup (not offline) via glslang + spirv-tools, gated by an explicit compiling session on `ShaderService` (`BeginCompilingSession`/`EndCompilingSession`/`IsCompilingSessionActive`; calling `CompileShader` outside a session auto-starts one with a warning). `Application::Run()` ends the session right after `SystemService::InitializeRenderSystem()`, so all pipeline construction (which loads and compiles `.vert`/`.frag`/`.geom` sources from `EngineAsset/Shader/`) is expected to happen during the render system's `Initialize()`, not later. `ShaderCompileOptions::m_Optimize` (tied to `BuildType::IsRelease` at each call site) runs an spirv-tools optimization + debug-info-stripping pass; debug builds keep full debug info instead.

## Conventions

- Naming: `gce` prefix on filenames (`gceFooService.h`), PascalCase types/methods, `m_` prefix on member variables, `I`-prefixed interfaces (`ISystem`, `ICamera`).
- Style is enforced via `.clang-format` (Google base, 4-space indent, 128 col limit, Allman braces, access modifiers indented) — run `clang-format` before committing rather than hand-matching style.
- Errors use `GCE_THROW_EXCEPTION` (`Core/gceException.h`), which throws `gce::Exception` carrying file/line only (no message) — the actual diagnostic goes through `LoggerService.Error(...)` immediately before the throw.
- `GraphicsService`'s debug object naming and command/queue labels (`SetDebugObjectName`, `Begin/InsertCommandLabel`, `Begin/InsertQueueLabel`) are compiled to no-ops in Release builds (`#if GCE_BUILD_TYPE_DEBUG`) — don't rely on them for anything but RenderDoc/Nsight-style debugging.
- Systems implement `ISystem` (`Initialize`/`Update`/`Shutdown`) and are added via `Application::AddApplicationSystem` → `SystemService::AddApplicationSystem` with an explicit `SimulationState` mask; scene-scoped gameplay systems go through `SystemService::AddSceneSystem` instead (see "SimulationState" above), and the single render system through `Application::SetRenderSystem` (see "Rendering pipeline" above).
