# 🧠 Pong + Custom Engine (Game-Driven Development Roadmap)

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
  Renderer.cpp / .h
  Input.cpp / .h
  Time.cpp / .h
  Math.cpp / .h
/game
  Pong.cpp / .h
  Paddle.cpp / .h
  Ball.cpp / .h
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
* [ ] Step 6.5: Add `MenuScene` option to choose between Pong and Breakout.
* [ ] Milestone Complete: Engine supports generic scenes with dynamic, data-driven entities.

---

# ⚠️ Common Pitfalls

* [ ] Overengineering too early
* [ ] Hardcoding game logic into engine
* [ ] Skipping refactoring
* [ ] Jumping to advanced graphics too soon

---

# 🚀 Long-Term Growth

## After Pong

* [ ] Build second game (Breakout / Snake / Shooter)
* [ ] Improve engine through reuse
* [ ] Add textures and sprites
* [ ] Add audio system
* [ ] Implement basic physics
* [ ] Consider ECS (Entity Component System)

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
