# 🧠 Link Engine — Game-Driven Development Roadmap

---

# 🎯 Project Intent & Constraints

## 🧠 Goals

* [ ] Learn **game development fundamentals**
* [ ] Build a **Pong clone from scratch**
* [ ] Do NOT use any existing game engine (e.g. Unity, Unreal)
* [ ] Build a **custom reusable game engine alongside the game**
* [ ] Improve the engine incrementally by building games
* [ ] Develop strong understanding of:

  * [ ] Game loop
  * [ ] Rendering
  * [ ] Input systems
  * [ ] Basic physics & collision
  * [ ] Code architecture

---

## 🚫 Constraints

* [ ] No game engines
* [ ] No high-level frameworks that abstract core systems
* [ ] Must implement manually:

  * [ ] Game loop
  * [ ] Input handling
  * [ ] Rendering flow (via low-level library)
  * [ ] Collision logic

---

## 🧰 Technology Choice

### ✅ Stack

* [ ] Language: **C++**
* [ ] Library: SDL2 (Simple DirectMedia Layer)

### 📌 Why SDL2

* [ ] Provides windowing, input, rendering basics
* [ ] Still low-level enough for engine learning
* [ ] Avoids OS-specific complexity
* [ ] Common backend layer in real engines

---

## 🧭 Development Philosophy

### 🧱 Game-Driven Engine Development

* [ ] Build Pong first
* [ ] When a feature is missing → implement it in engine
* [ ] Never build systems “just in case”

### 🔁 Iterative Growth Loop

* [ ] Implement Pong feature
* [ ] Hit limitation
* [ ] Improve engine
* [ ] Resume Pong
* [ ] Refactor when needed

---

## ⚠️ Reality Check

* [ ] This is a **learning-focused engine** that will evolve toward a **Pearl Abyss–style proprietary engine** over time
* [ ] The long-term goal is a modular, reusable, high-performance engine — but we reach it incrementally, never by over-engineering
* [ ] Focus on understanding first, scale later
* [ ] The engine must support **2D and 3D games**, **open world action-adventure** (Crimson Desert–style), **and MMOs** (BDO-style) — the architecture must be genre-flexible, not locked to one game type or dimension
* [ ] Currently 2D (Vector2, flat transforms, SDL2). The 2D→3D transition should be a **data type swap** (Vector2→Vector3, float rotation→Quaternion), not a structural rewrite. The component/system architecture doesn't care about dimensionality.
* [ ] The engine must be **cross-platform** (Windows, Linux, macOS). All library choices (SDL2, ImGui, nlohmann/json, tinyfiledialogs) are already cross-platform. A `CMakeLists.txt` now exists for Linux builds (Ubuntu 24.04). The `.vcxproj` remains the primary Windows build. A dedicated cross-platform milestone (M13) will unify these into CMake as the single source of truth.
* [ ] Current OOP component system is a stepping stone; it will evolve toward a **hybrid ECS** (data-oriented for performance-critical paths, OOP for convenience where it doesn't matter)
* [ ] **ECS transition must be smooth, not a rewrite.** Current code should follow patterns that map cleanly onto ECS later:
  * Components = **data containers** (minimal logic, no cross-component calls in Update)
  * Game logic lives in **Scene/System-level code** that operates on components externally (this naturally becomes ECS Systems)
  * Avoid component-to-component dependencies — components read shared state (Transform) but don't reach into siblings
  * The `AddComponent` / `GetComponent` API stays as the user-facing convenience layer; only the backend storage changes during ECS migration

---

## 🎯 Success Criteria

* [ ] Rebuild Pong in 1–2 hours
* [ ] Build a second game quickly
* [ ] Engine reused across projects
* [ ] Clean separation between engine and game

---

# 📁 Project Structure

```id="proj-structure"
/engine
  /app                     — Layer 4: Application shell (entry point, editor)
    Application.cpp / .h   —   Game loop, SDL init, system orchestration
    Editor.cpp / .h        —   [M7] Dear ImGui editor UI
    Project.cpp / .h       —   [M12] Project state atom (name, directory, defaultScene)
  /ecs                     — Layer 2: Entity-Component model
    Component.h            —   [M8] Component base class (pure atom)
    ComponentTypeID.h      —   [M10] Compile-time type ID generator
    ComponentRegistry.cpp / .h — [M12] Type name → factory map for serialization
    Serializer.cpp / .h    —   [M12] External serialize/deserialize via Reflection properties
    GameObject.h           —   Molecule: bag of component atoms with O(1) type-indexed lookup
    Scene.h                —   Scene base class with Template Method
    SceneManager.cpp / .h  —   Scene lifecycle and swapping
    /components            —   Layer 3: Atoms (pure data, no behavior)
      TransformComponent.h —     position, scale, rotation
      BoxRendererComponent.h —   width, height, color
      RigidBodyComponent.h —     velocity
      BoxColliderComponent.h —   width, height (collision shape)
    /systems               —   Layer 3: Laws (external systems acting on atoms)
      RenderSystem.h       —     [M10.1] Reads BoxRenderer + Transform, draws to screen
      MovementSystem.h     —     [M10.3] Reads RigidBody + Transform, applies velocity
  /platform                — Layer 2: OS/SDL boundary
    Window.cpp / .h        —   SDL_Window ownership, creation/destruction
    Input.cpp / .h         —   Keyboard state wrapper
    Audio.cpp / .h         —   SDL_mixer wrapper
  /reflection              — Layer 3: Introspection
    Reflection.cpp / .h    —   [M9] External reflection registry
  /rendering               — Layer 3: Draw backend
    Renderer.cpp / .h      —   SDL_Renderer ownership, drawing primitives, TTF text
  /shared                  — Layer 1: Foundation (depends on nothing)
    Math.h                 —   Vector2, FRect, Color, KeyCode, AABB collision
    Time.cpp / .h          —   Delta time calculation
    PropertyDescriptor.h   —   [M9] Property metadata types and PROPERTY() macro
/game                        — (empty — game-specific scenes removed; games are now built through the editor)
/third_party
  /SDL2-2.30.11
  /SDL2_ttf-2.22.0
  /SDL2_mixer-2.8.0
  /imgui                   — [M7] Dear ImGui (docking branch)
  /nlohmann                — [M12] JSON library (header-only)
  /tinyfiledialogs         — [M12] Cross-platform native file dialogs (single .c/.h)
/assets
  font.ttf, bounce.wav, score.wav
main.cpp
CMakeLists.txt                 — Cross-platform build (Linux/macOS via CMake)
README.md                      — Setup & build instructions for Windows and Ubuntu

Directory sort order (alphabetical = dependency order, top-down):
  app/ → ecs/ → platform/ → reflection/ → rendering/ → shared/
  Entry point first, foundation last.
```

---

# 🟦 ENGINE (Evolves as Needed)

## 🧱 Core Systems

* [ ] Initialize SDL
* [ ] Create window
* [ ] Create renderer
* [ ] Basic game loop (run/exit control)

## 🎮 Input System

* [ ] Keyboard state tracking
* [ ] Key press detection
* [ ] Key release detection

## ⏱ Time System

* [ ] Delta time calculation
* [ ] Frame-independent movement

## 🎨 Renderer System

* [ ] Clear screen
* [ ] Draw rectangle
* [ ] Present frame

## 🧩 GameObject System

* [ ] Base GameObject class

  * [ ] update()
  * [ ] render()

## 🎬 Scene System

* [ ] Scene class
* [ ] Manage multiple objects

## ⚙️ Math / Utilities

* [ ] Vector2 struct/class
* [ ] Basic collision helpers

## 🔊 Audio System (later)

* [ ] Play sound
* [ ] Load audio

## 📂 Resource Management (later)

* [ ] Load textures
* [ ] Cache assets

---

# 🟩 PONG (Drives Engine Development)

## 🎮 Game Setup

* [ ] Initialize engine
* [ ] Create window
* [ ] Start game loop

## 🏓 Paddle

* [ ] Create paddle object
* [ ] Movement using input
* [ ] Clamp within screen bounds

## ⚽ Ball

* [ ] Position + velocity
* [ ] Movement using delta time
* [ ] Reset position on score

## 💥 Collision

* [ ] Ball vs top/bottom walls
* [ ] Ball vs paddles
* [ ] Bounce logic

## 🧮 Score System

* [ ] Track player scores
* [ ] Display score (basic)

## 🔁 Game Flow

* [ ] Reset after scoring
* [ ] Restart logic

## 🖥 Rendering

* [ ] Draw paddles
* [ ] Draw ball
* [ ] Draw score (optional early)

---

# 🔁 DEVELOPMENT LOOP (Always Repeat)

* [ ] Implement Pong feature
* [ ] Identify limitation
* [ ] Pause game development
* [ ] Improve engine
* [ ] Resume Pong

---

# 🧪 Example Iterations

* [ ] Cannot move paddle

  * [ ] Build input system
* [ ] Movement tied to FPS

  * [ ] Implement delta time
* [ ] Collision messy

  * [ ] Add math/collision helpers
* [ ] Rendering repetitive

  * [ ] Improve renderer API

---

# 🎯 Milestones

## 🟢 Milestone 1 — Window + Loop
* [x] Step 1.1: Create an `SDL_Window` and verify creation
* [x] Step 1.2: Add `SDL_Delay` to see the window briefly
* [x] Step 1.3: Basic Event Loop (Wait for `SDL_QUIT`)
* [x] Step 1.4: Initialize `SDL_Renderer` and clear screen with color
* [x] Milestone Complete: Game loop runs stable and window stays open

## 🟢 Milestone 2 — Playable Pong

* [x] Step 2.1: Draw a static paddle (white rectangle) on screen
* [x] Step 2.2: Keyboard input to move the paddle up/down
* [x] Step 2.3: Add delta time for frame-independent movement
* [x] Step 2.4: Clamp paddle within screen bounds
* [x] Step 2.5: Draw and move the ball
* [x] Step 2.6: Ball collision with top/bottom walls (bounce)
* [x] Step 2.7: Ball collision with paddles (bounce)
* [x] Step 2.8: Score system + ball reset on miss
* [x] Milestone Complete: Pong is fully playable in a single file

## 🟢 Milestone 3 — Basic Engine Formed

* [x] Step 3.1: Extract Time system (delta time calculation)
* [x] Step 3.2: Extract Input system (keyboard state wrapper)
* [x] Step 3.3: Extract Renderer/Window setup and Application core
* [x] Step 3.4: Extract Game logic (Pong class) and clean up main.cpp
* [x] Code separated cleanly into `engine/` and `game/`

## 🟢 Milestone 4 — Refactor Success (Engine Polish)

* [x] Step 4.1: Math & Collision Utilities
  * [x] Create `engine/Math.h` with `Vector2` struct.
  * [x] Add basic AABB intersection helper.
  * [x] Refactor `Pong` class to use `Vector2` for positions and velocities.
* [x] Step 4.2: GameObject & Scene Abstraction
  * [x] Create `GameObject` base class with `update()` and `render()`.
  * [x] Refactor Paddle and Ball into separate classes inheriting from `GameObject`.
  * [x] Manage objects in `PongApp` via a simple list or array.
* [x] Step 4.3: Game Polish (Audio & UI)
  * [x] Add basic text rendering for the score (SDL_ttf or simple bitmapped text).
  * [x] Add basic audio system for bounce and score sounds (SDL_mixer).
* [x] Milestone Complete: Pong is cleaner, and engine is robust enough for other games.

## 🟢 Milestone 5 — Scene Management & Second Game

* [x] Step 5.1: Create `engine/Scene` interface (`Update`, `Render`, `OnEnter`, `OnExit`).
* [x] Step 5.2: Create `engine/SceneManager` to hold and swap the active scene.
* [x] Step 5.3: Refactor `Application` to run via `SceneManager` instead of a hardcoded game.
* [x] Step 5.4: Refactor `PongApp` into `PongScene`.
* [x] Step 5.5: Create a basic `MenuScene` to prove the engine can hot-swap scenes dynamically.
* [x] Milestone Complete: Engine is now a generic application that can manage scenes (providing the foundation for future project loading).

## 🟢 Milestone 6 — Dynamic GameObjects & Second Game (Breakout)

* [x] Step 6.1: Upgrade `Scene` base class to hold a `std::vector<std::unique_ptr<GameObject>>`.
* [x] Step 6.2: Implement automatic `Update()` and `Render()` loops in the base `Scene` to iterate through the vector.
* [x] Step 6.3: Refactor `PongScene` to use this new dynamic list instead of hardcoded member variables.
* [x] Step 6.4: Create `BreakoutScene` and basic `Brick`, `Paddle`, and `Ball` components (reusing engine/math logic).
* [x] ~~Step 6.5~~: Skipped — replaced by the visual editor pivot (Milestone 7+).
* [x] Milestone Complete: Engine supports generic scenes with dynamic, data-driven entities. Editor pivot begins.

## 🔵 Milestone 7 — Dear ImGui Integration & Editor Shell (Link Engine Editor)

* [x] Step 7.1: Download Dear ImGui (docking branch), place in `third_party/imgui/`, add to VS project, verify compile.
* [x] Step 7.2: Add `GetSDLWindow()` / `GetSDLRenderer()` accessors to `Renderer`.
* [x] Step 7.3: Modify `Input::Update()` to share SDL events with ImGui (`ImGui_ImplSDL2_ProcessEvent`).
* [x] Step 7.4: Create `Editor` class — init ImGui with docking enabled, render a basic test window.
* [x] Step 7.5: Build the editor layout: Menu Bar + 3 docked panels (Hierarchy, Inspector, Viewport).
* [x] Step 7.6: Implement Edit/Play mode toggle (button in toolbar).
* [x] Milestone Complete: ImGui renders a professional docked editor alongside the game.

## 🔵 Milestone 8 — Component System (Pong Rebuild)

* [x] Step 8.1: Create `engine/Component` base class.
* [x] Step 8.2: Upgrade `GameObject` to hold `std::vector<unique_ptr<Component>>` with `AddComponent<T>()` / `GetComponent<T>()`.
* [x] Step 8.3: Create `TransformComponent` (`Vector2 position`, `Vector2 scale`, `float rotation`).
* [x] Step 8.4: Create `BoxRendererComponent` (`int width`, `int height`, `SDL_Color color`; reads position from `TransformComponent`).
* [x] Step 8.5: Test: manually build a Pong paddle using components (GameObject + Transform + BoxRenderer), verify identical rendering.
* [x] Step 8.6: Create `RigidBodyComponent` and `BoxColliderComponent`.
* [x] Step 8.7: Rebuild all Pong objects (both paddles + ball) using the component system.
* [x] Step 8.8: Verify PongScene still plays identically with component-based objects.
* [x] Milestone Complete: Pong runs on a component-based architecture.

## 🟢 Milestone 9 — External Reflection System

* [x] Step 9.1: Create `PropertyDescriptor`, `PropertyList`, and external `Reflection` system (registry that observes components without them knowing — follows Atomic Design principle).
* [x] Step 9.2: Register all 4 components (Transform, BoxRenderer, RigidBody, BoxCollider) in `Reflection.cpp`. Components unchanged — pure atoms.
* [x] Milestone Complete: Reflection system observes components externally. Components have zero awareness of the editor or reflection.

## 🔵 Milestone 10 — Atomic Architecture Refactor

> **Why now:** The roast revealed that 3 of 4 components contain behavior that violates the Universal Principle. Components act as their own physics/rendering/collision systems instead of being pure data atoms. The `Component` base class invites this with `virtual Update()` and `virtual Render()`. Fixing this *before* building the editor UI ensures the editor is built on the correct foundation.
>
> **Strategy:** Build new external systems alongside the old behavior, swap one at a time, verify Pong plays identically at every step, then strip the old code.

### Phase 1 — External Systems & Pure Data Components

* [x] Step 10.1: Create `engine/systems/RenderSystem` — iterates GameObjects, finds `BoxRendererComponent` + `TransformComponent`, draws them. Wired into `Scene::Render()`. Also introduced `ComponentTypeID` (compile-time type IDs) and upgraded `GameObject::GetComponent<T>()` from O(n) `dynamic_cast` scan to O(1) array index.
* [x] Step 10.2: Strip `BoxRendererComponent` — remove `Render()` override, remove `#include "Renderer.h"` and `#include "GameObject.h"`. Component becomes pure data (but still uses `SDL_Color` — fixed in 10.2.1).
* [x] Step 10.2.1: Create engine-owned `Color` struct (in `Math.h`). Replace `SDL_Color` in `BoxRendererComponent` with `Color`. `RenderSystem` converts `Color → SDL_Color` at the rendering boundary. Remove `#include <SDL.h>` from `BoxRendererComponent.h`.
* [x] Step 10.2.2: Create engine-owned `KeyCode` enum. Replace `SDL_Scancode` in `Input.h` public interface with `KeyCode`. `Input.cpp` maps `KeyCode → SDL_Scancode` internally. Update all callers (`PongScene`, etc.).
* [x] Step 10.2.3: Replace `Uint32` with `uint32_t` in `Time.h`. Remove `#include <SDL.h>` from the header (keep in `.cpp`).
* [x] Step 10.3: Create `engine/systems/MovementSystem` — iterates GameObjects, finds `RigidBodyComponent` + `TransformComponent`, applies `position += velocity * deltaTime`. Wire into update path.
* [x] Step 10.4: Strip `RigidBodyComponent` — remove `Update()` override, remove `#include "GameObject.h"`. Component becomes pure data: `{ Vector2 velocity }`.
* [x] Step 10.5: Strip `BoxColliderComponent::GetRect()` — move rect-building into `PongScene::OnUpdate()` (or a future CollisionSystem). Component becomes pure data: `{ int width, int height }`. Remove `#include "GameObject.h"`.
* [x] Step 10.6: Clean `Component` base class — remove `virtual void Update(float)` and `virtual void Render()`. A Component is now: owner pointer + `Init()` + virtual destructor.
* [x] Step 10.7: Clean `GameObject` — remove the Update/Render component-iteration loops. GameObject becomes a pure molecule: a bag of components with `AddComponent`/`GetComponent`. Scene and Systems handle all behavior.

### Phase 2 — Decouple Input from Editor

* [x] Step 10.8: Refactor event flow — `Application::Run()` owns SDL event polling and distributes to `Editor::ProcessEvent()` and checks `SDL_QUIT` directly. `Input` no longer polls events or knows about ImGui — it just refreshes keyboard state. Removed `#include <imgui.h>`, `#include <imgui_impl_sdl2.h>`, `WasQuitRequested()`, and `s_QuitRequested` from Input. Added `Editor::ProcessEvent(const void*)` to receive events without leaking SDL types into the header.

### Phase 3 — Split Renderer Concerns

* [x] Step 10.9: Extract `engine/Window` — owns `SDL_Window*`, creation/destruction, size queries. `Renderer` keeps `SDL_Renderer*` and drawing primitives. Update `Editor::Init()` to get window handle from `Window`.
* [x] Step 10.10: Fix `Renderer::DrawText()` — add engine `Color` parameter instead of hardcoded white. Renderer converts to `SDL_Color` internally.

### Phase 4 — Dead Code Cleanup

* [x] Step 10.11 + 10.12: Delete legacy Breakout and Menu files (10 files), remove from `.vcxproj`. Remove ImGui smoke-test print and `#include <imgui.h>` / `<iostream>` from `main.cpp`.

### Phase 5 — Instance-Based Engine Systems (Deferred to after M11)

> **Why:** Static god-object systems (Renderer, Input, Time, Audio, SceneManager) violate atomic design at the module level. Each is a hardwired singleton that every atom can reach into from anywhere. Converting to instance-based systems makes each module a true atom — ownable, composable, replaceable, testable.
>
> **Deferred:** Phase 5 is independent of the editor UI work (M11). The editor can be built and used with the current static systems. Instance-based refactoring will resume after M11 is complete, before M12 (Serialization). This avoids blocking visible editor progress on internal plumbing.

* [ ] Step 10.13: Convert `Time` to instance — `Application` owns a `Time` instance, passes delta time through the update path. Remove all static members.
* [ ] Step 10.14: Convert `Input` to instance — `Application` owns an `Input` instance, provides access to systems that need it (e.g., game scenes receive it via update parameters or a context object).
* [ ] Step 10.15: Convert `Audio` to instance — `Application` owns an `Audio` instance. Game scenes receive it via a context/services parameter.
* [ ] Step 10.16: Convert `Renderer` to instance — `Application` owns a `Renderer` instance. `RenderSystem` receives it as a dependency. Drawing calls go through the instance, not static methods.
* [ ] Step 10.17: Convert `SceneManager` to instance — `Application` owns it directly. No more static scene state.
* [ ] Step 10.18: Create `EngineContext` struct — bundles references to all engine system instances (`Time&`, `Input&`, `Audio&`, `Renderer&`, `SceneManager&`). Passed into `Scene::Update()` and `Scene::Render()` so game code accesses systems through the context, not globals.
* [ ] Step 10.19: Verify Pong plays identically with all systems instance-based. No static mutable state remains in engine systems.

* [ ] Milestone Complete: Every component is a pure data atom. External systems are the laws. Engine modules are instances, not god objects. Pong plays identically. *(Phases 1–4 complete; Phase 5 deferred to after M11.)*

## 🔵 Milestone 11 — Editor Object Creation & Inspection

* [x] Step 11.1: Build Hierarchy panel (list GameObjects by name, click to select).
* [x] Step 11.2: Build Inspector panel (iterate components → iterate properties → render ImGui widgets).
* [x] Step 11.3: Verify live editing: change a paddle's color/position in Inspector, see it update in viewport.
* [x] Step 11.4: Add "Create GameObject" button and right-click "Delete" context menu in Hierarchy panel.
* [x] Step 11.5: Add "Add Component" dropdown in Inspector panel.
* [x] Milestone Complete: Editor can create, delete, inspect, and live-edit game objects and their components.

## 🔵 Milestone 11.5 — Clean Code Audit & Architecture Documentation

> **Why now:** Before diving into serialization (M12), ensure the entire codebase follows Clean Code principles and is easy to understand at a glance. This is also the right time to document the architecture — the system is stable and complete enough to map, but small enough to fit in one clear diagram.

* [x] Step 11.5.1: Create `ARCHITECTURE.md` — system overview, module dependency graph (text-based), data flow, atom/law classification of every file.
* [x] Step 11.5.2: Audit `engine/Application.cpp` — extracted `InitializeSystems()`, `ShutdownSystems()`, `PollEvents()`, `UpdateSystems()`, `RenderFrame()`. All functions 2–8 lines.
* [x] Step 11.5.3: Audit `engine/Scene.h` — extracted `RemoveDeadObjects()`, idiomatic `RemoveGameObject()`, `Update()` reads as prose.
* [x] Step 11.5.3.5: Viewport render-to-texture — scene renders into `SDL_Texture`, displayed in ImGui Viewport panel via `ImGui::Image()` with aspect-ratio scaling and centering.
* [x] ~~Step 11.5.4~~: Skipped — PongScene is temporary game code that will be replaced when games are built through the editor (M12).
* [x] Step 11.5.5: Audit all remaining engine files — removed "what" comments from Audio, replaced `Uint8` with `uint8_t` in Renderer, extracted `InitTTF()` from `Renderer::Init()`. Input, Time, Window, SceneManager already clean.
* [x] Step 11.5.6: Final review pass — read the entire codebase top-to-bottom, confirm every file reads like prose.
* [x] Milestone Complete: Every file follows Clean Code, architecture is documented, codebase is easy to re-internalize.

## 🔵 Milestone 12 — Scene Serialization & Project System

* [x] Step 12.1: Integrate `nlohmann/json` (header-only) into `third_party/`.
* [x] Step 12.2: Create `ComponentRegistry` (type name → factory function map).
* [x] Step 12.3: Create external `Serializer` — generic serialize/deserialize driven by Reflection properties. Components unchanged.
* [x] Step 12.4: Add `Serializer::SaveScene()` / `LoadScene()` — scene-level serialize/deserialize + file I/O. Scene stays a pure atom (no serialization awareness).
* [x] Step 12.5: Wire File → Save Scene / Load Scene in editor menu. Integrated `tinyfiledialogs` (cross-platform native file dialogs). New Scene clears all objects, Save/Open use native Windows file picker (`.json` filter). Added `Scene::Clear()` method.
* [x] Step 12.6: Create `.linkproject` file format and File → New/Open Project. `Project` class holds name/directory/defaultScene. `Serializer` handles create/save/load. Editor menu: New Project (folder picker + name input), Open Project (`.linkproject` filter). Title bar shows project name. Scene dialogs default to `<project>/scenes/`.
* [x] Step 12.7a: Remove default PongScene, boot into empty editor scene. Implement seamless project workflow: New Project auto-creates `scenes/scene.json`, Save Project auto-saves scene silently, Open Project auto-loads default scene.
* [ ] Step 12.7b: 🎯 **Rebuild Pong entirely through the editor** — place paddles, ball via UI, save, load, play.
* [ ] Milestone Complete: Link Engine is a fully functional visual editor capable of creating games.

---

# ⚠️ Common Pitfalls

* [ ] Overengineering too early
* [ ] Hardcoding game logic into engine
* [ ] Skipping refactoring
* [ ] Jumping to advanced graphics too soon

---

# 🚀 Long-Term Growth (Future Milestones)

## Architectural Trajectory — From Pong to Crimson Desert / BDO

The engine is being built incrementally, but each phase should keep the door open for the next.
Decisions at each milestone should favor the **hybrid/scalable option** when the cost is similar.
The target is a **genre-flexible engine** capable of both open world action-adventure (Crimson Desert–style) and MMO (BDO-style).

**ECS Migration Principle:** The OOP→ECS transition should be a backend swap, not a rewrite.
- `AddComponent<T>()` / `GetComponent<T>()` stay as the user-facing API
- Components stay as data containers (position, velocity, color — not behavior)
- Game logic already lives in Scene-level code that reads/writes components externally → these naturally become ECS Systems
- When M15 arrives, we swap the storage (`vector<unique_ptr<Component>>` → contiguous typed arrays) and formalize Systems, but game code and editor code barely change
- **M10 accelerates this:** By M10's end, components are already pure data and external Systems already exist — the ECS migration becomes purely a storage optimization, not an architectural shift

```
Current (M9)          Near-term (M13-M18)         Long-term (M19+)
─────────────         ───────────────────         ─────────────────
VS-only build     →   CMake cross-platform      → CI on Windows + Linux + macOS
OOP Components    →   Hybrid ECS                → Full data-oriented ECS
2D (Vector2)      →   2D + 3D math types        → Seamless 2D/3D game support
SDL2 Renderer     →   GPU API (DirectX/Vulkan)  → Custom render pipeline (PBR, shadows, post-FX)
Single-threaded   →   Job system basics         → Multi-threaded subsystems (render, physics, net)
Manual AABB       →   Physics middleware         → Custom physics w/ broadphase + callbacks
No networking     →   Basic client-server        → Server-authoritative MMO architecture
ImGui overlay     →   Standalone editor app      → Full editor suite (asset browser, world editor)
Heap alloc        →   Object pools              → Custom allocators (arena, pool, frame)
Load files raw    →   Asset pipeline basics      → Offline asset cooking + binary archives
One scene active  →   Scene streaming basics     → Seamless open world (chunked, LOD, streaming)
```

## After Editor Foundation (M13+)

* [ ] **M13 — Cross-Platform Build System:** Unify build under CMake as the single source of truth. A `CMakeLists.txt` already exists for Linux (pkg-config for SDL2). Extend it to support Windows (point to `third_party/` SDL2 binaries). Retire `.vcxproj`. Verify build on Windows (MSVC via CMake) and Linux (GCC/Clang). Audit code for platform-specific assumptions (paths, types). Set up CI (GitHub Actions) for multi-platform builds.
* [ ] **M14 — Script Components:** `ScriptComponent` base class with `OnStart()`, `OnUpdate()`, `OnCollision()`. C++ scripts attachable via editor UI. Game logic moves from Scene subclasses to reusable script components.
* [ ] **M15 — ECS Hybrid:** Migrate component storage from `vector<unique_ptr<Component>>` to contiguous typed arrays. Formalize System classes. Evaluate EnTT/Flecs integration. Keep OOP convenience API (`AddComponent`/`GetComponent`) as a wrapper. Support multiple components of the same type (storage swap from single-slot array to vector per type ID — trivial refactor, localized to `GameObject.h`).
* [ ] **M16 — Asset Manager:** Texture loading, sprite rendering, asset browser panel in editor.
* [ ] **M17 — Physics System:** Proper physics with collision callbacks, replacing manual AABB checks. Evaluate PhysX/Bullet/Jolt or custom broadphase.
* [ ] **M18 — Binary Export:** "Build" button that exports scene JSON to optimized binary for production runtime.
* [ ] Rebuild Breakout through the editor (after M12 is complete)
* [ ] Build third game (Snake / Shooter) to stress-test the editor workflow

## Horizon (M18+) — Open World & MMO Readiness

* [ ] **M19 — GPU Rendering:** Migrate from SDL2 Renderer to DirectX 11/12 or Vulkan. Shader pipeline, materials, basic lighting.
* [ ] **M20 — Memory & Performance:** Custom allocators (pool, arena, frame). Object pools for frequently spawned entities. Data locality optimizations.
* [ ] **M21 — Multi-threading:** Job system / task scheduler. Separate render and game threads. Thread-safe entity access patterns.
* [ ] **M22 — World Streaming:** Chunked world loading/unloading. Spatial partitioning (grid/octree). Level-of-detail (LOD) system.
* [ ] **M23 — Networking Foundation:** Client-server architecture. Entity replication. State synchronization. Server-authoritative model.
* [ ] **M24 — Open World Game:** Build a small open world game to stress-test streaming, LOD, and performance at scale.
* [ ] **M25 — MMO Prototype:** Multiplayer test with server authoritative movement, entity interpolation, and basic MMO systems.

---

# 🧠 Notes for Codex / Future You

* Always prioritize **small working steps**
* Keep changes incremental
* Prefer simple solutions → refactor later
* Engine evolves only when required by the game
* Avoid unnecessary abstraction early

---

# ✅ Progress Log

* [x] Project initialized
* [x] SDL setup working
* [x] First frame rendered
* [x] First input handled
* [x] Paddle moves
* [x] Ball moves
* [x] Collision works
* [x] Game playable

---

**End of roadmap**
