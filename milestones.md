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
  Application.cpp / .h     — Game loop, SDL init
  Renderer.cpp / .h        — SDL2 rendering, TTF text
  Input.cpp / .h           — Keyboard state, event polling
  Time.cpp / .h            — Delta time calculation
  Math.h                   — Vector2, FRect, AABB collision
  Audio.cpp / .h           — SDL_mixer wrapper
  GameObject.h             — Base game object (evolving to component model)
  Scene.h                  — Scene base class with Template Method
  SceneManager.cpp / .h    — Scene lifecycle and swapping
  Editor.cpp / .h          — [NEW M7] Dear ImGui editor UI
  Component.h              — [NEW M8] Component base class (pure atom — no external system awareness)
  /components              — [NEW M8] TransformComponent, BoxRendererComponent, etc.
  PropertyDescriptor.h     — [NEW M9] Property metadata types and PROPERTY() macro
  Reflection.cpp / .h      — [NEW M9] External reflection registry (observes components without them knowing)
  ComponentRegistry.h      — [NEW M10] Type registry for serialization
  ProjectFile.h            — [NEW M10] .linkproject format
/game
  PongScene.cpp / .h       — Pong game scene
  Paddle.cpp / .h          — Pong paddle (legacy, migrating to components)
  Ball.cpp / .h            — Pong ball (legacy, migrating to components)
  BreakoutScene.cpp / .h   — Breakout game scene (on hold)
  BreakoutPaddle.cpp / .h  — Breakout paddle (on hold)
  BreakoutBall.cpp / .h    — Breakout ball (on hold)
  Brick.cpp / .h           — Breakout brick (on hold)
  MenuScene.cpp / .h       — Menu scene (legacy)
/third_party
  /SDL2-2.30.11
  /SDL2_ttf-2.22.0
  /SDL2_mixer-2.8.0
  /imgui                   — [NEW M7] Dear ImGui (docking branch)
  /nlohmann                — [NEW M10] JSON library (header-only)
/assets
  font.ttf, bounce.wav, score.wav
main.cpp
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

## 🔵 Milestone 9 — Editor Object Creation & Inspection

* [x] Step 9.1: Create `PropertyDescriptor`, `PropertyList`, and external `Reflection` system (registry that observes components without them knowing — follows Atomic Design principle).
* [x] Step 9.2: Register all 4 components (Transform, BoxRenderer, RigidBody, BoxCollider) in `Reflection.cpp`. Components unchanged — pure atoms.
* [ ] Step 9.3: Build Hierarchy panel (list GameObjects by name, click to select).
* [ ] Step 9.5: Build Inspector panel (iterate components → iterate properties → render ImGui widgets).
* [ ] Step 9.6: Verify live editing: change a paddle's color/position in Inspector, see it update in viewport.
* [ ] Step 9.7: Add "Create GameObject" and "Delete" buttons in Hierarchy panel.
* [ ] Step 9.8: Add "Add Component" dropdown in Inspector panel.
* [ ] Milestone Complete: Editor can create, delete, inspect, and live-edit game objects and their components.

## 🔵 Milestone 10 — Scene Serialization & Project System

* [ ] Step 10.1: Integrate `nlohmann/json` (header-only) into `third_party/`.
* [ ] Step 10.2: Create `ComponentRegistry` (type name → factory function map).
* [ ] Step 10.3: Implement `Serialize()` / `Deserialize()` on all components.
* [ ] Step 10.4: Implement `Scene::SaveToFile()` and `Scene::LoadFromFile()`.
* [ ] Step 10.5: Wire File → Save Scene / Load Scene in editor menu.
* [ ] Step 10.6: Create `.linkproject` file format and File → New/Open Project.
* [ ] Step 10.7: 🎯 **Rebuild Pong entirely through the editor** — place paddles, ball via UI, save, load, play.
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
- When M12 arrives, we swap the storage (`vector<unique_ptr<Component>>` → contiguous typed arrays) and formalize Systems, but game code and editor code barely change

```
Current (M8)          Near-term (M11-M15)         Long-term (M16+)
─────────────         ───────────────────         ─────────────────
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

## After Editor Foundation (M11+)

* [ ] **M11 — Script Components:** `ScriptComponent` base class with `OnStart()`, `OnUpdate()`, `OnCollision()`. C++ scripts attachable via editor UI. Game logic moves from Scene subclasses to reusable script components.
* [ ] **M12 — ECS Hybrid:** Extract shared logic into System classes. Components become more data-oriented. Evaluate EnTT/Flecs integration. Keep OOP convenience API as a wrapper where appropriate.
* [ ] **M13 — Asset Manager:** Texture loading, sprite rendering, asset browser panel in editor.
* [ ] **M14 — Physics System:** Proper physics with collision callbacks, replacing manual AABB checks. Evaluate PhysX/Bullet/Jolt or custom broadphase.
* [ ] **M15 — Binary Export:** "Build" button that exports scene JSON to optimized binary for production runtime.
* [ ] Rebuild Breakout through the editor (after M10 is complete)
* [ ] Build third game (Snake / Shooter) to stress-test the editor workflow

## Horizon (M16+) — Open World & MMO Readiness

* [ ] **M16 — GPU Rendering:** Migrate from SDL2 Renderer to DirectX 11/12 or Vulkan. Shader pipeline, materials, basic lighting.
* [ ] **M17 — Memory & Performance:** Custom allocators (pool, arena, frame). Object pools for frequently spawned entities. Data locality optimizations.
* [ ] **M18 — Multi-threading:** Job system / task scheduler. Separate render and game threads. Thread-safe entity access patterns.
* [ ] **M19 — World Streaming:** Chunked world loading/unloading. Spatial partitioning (grid/octree). Level-of-detail (LOD) system.
* [ ] **M20 — Networking Foundation:** Client-server architecture. Entity replication. State synchronization. Server-authoritative model.
* [ ] **M21 — Open World Game:** Build a small open world game to stress-test streaming, LOD, and performance at scale.
* [ ] **M22 — MMO Prototype:** Multiplayer test with server authoritative movement, entity interpolation, and basic MMO systems.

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
