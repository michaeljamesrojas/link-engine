# Link Engine — Project Instructions

> **Always read `milestones.md`, `progress.md`, and `ARCHITECTURE.md` at the start of every session.**
> - `milestones.md` — active roadmap, milestones, project structure, and tech stack
> - `progress.md` — full log of every decision, verification, and architectural choice made so far
> - `ARCHITECTURE.md` — narrative walkthrough of how the entire system works ("what happens when...?" for each major scenario)
>
> **"md files"** = `CLAUDE.md`, `milestones.md`, `progress.md`, and `ARCHITECTURE.md`. When the user says "update md files," update whichever of these four are applicable to the change.

---

## 🔭 Long-Term Vision
- **Engine Aspiration:** This engine will evolve toward a **Pearl Abyss–style proprietary engine** (inspired by their Black Desert / BlackSpace engines). The long-term goal is a modular, reusable, high-performance engine written in C/C++ that can power multiple games.
- **Why Proprietary:** Full control over development quality, deep optimization for specific game needs, and no reliance on third-party engine licensing.
- **Incremental Path:** We reach that vision one tiny step at a time — never by over-engineering up front.

---

## 🚫 Build & Test Policy
- **Do NOT attempt to build the project.** The user will compile and build manually in Visual Studio.
- **Do NOT attempt to run or test the application.** The user will run and manually verify each step.
- Focus only on writing/editing code and explaining changes.

---

## 🛠 Incremental Development
- **Smallest Possible Steps:** Never build large systems at once. Start with the absolute minimum (e.g., a `main` function that just returns 0).
- **Verify Every Step:** Every change must be verified (compiled and run) before moving to the next.
- **Game-Driven:** Only add features to the engine when the game specifically requires them.
- **No Overengineering:** Do not add abstractions until they are actually needed to simplify existing, working code.
- **No Assumptions:** Always check the actual code before making architectural decisions or proposing refactoring steps. Do not assume the current state of the codebase based on general patterns.
- **Document Decisions:** Significant technical decisions or changes in direction must be recorded in `progress.md`.
- **Proactive Micro-Steps:** Always propose the next "very minor step" based on the current milestone and overall goals.
- **Granular Milestones:** Suggest breaking down existing milestones into more granular steps if they feel too broad.
- **MD Files Accompany Changes:** Always update the relevant md files (`milestones.md`, `progress.md`, `CLAUDE.md`) alongside every code change — not as a separate step. When the user verifies or agrees to the change, everything should already be commit-ready without an explicit request to update md files.
- **Confirm Staged Changes:** Before performing a git commit, always ask the user if they have reviewed the staged changes and wait for their explicit confirmation.

---

## 🎯 Decision-Making Priority
- **Always consider performance.** Every recommendation — data structure, algorithm, pattern, API design — must account for runtime cost. This is a game engine; performance is not optional. Prefer cache-friendly data layouts, O(1) lookups, contiguous memory, and minimal indirection. Avoid unnecessary allocations, virtual dispatch, and RTTI in hot paths.
- **When presenting alternatives, the recommended option must be the one that best satisfies both:**
  1. **Closest to the Universal Principle** — most atomic, least coupling, cleanest separation of data and behavior
  2. **Most performant** — fastest at runtime, most cache-friendly, least overhead
- If these two goals conflict, explain the trade-off clearly. But in most cases they align — atomic data-oriented design *is* the performant choice.

---

## 🌌 The Universal Principle — Atomic Design

> **This is the foundational principle of the entire engine. Every other guideline in this document is a consequence of this one.**

> **Inspiration:** The architecture of the universe itself — the most successful, scalable, and enduring design ever created. God built reality not from hard, indivisible objects, but from **composition and external laws all the way down.** An atom is not a solid thing — it is quarks bound by the strong force into protons and neutrons, electrons held by electromagnetism into orbitals. Quarks themselves are interactions of deeper fields. There is no hard bottom — only layers of simple parts composed under external laws, none of which know about the layers above. Yet from that recursive simplicity, everything emerges: stars, oceans, life, consciousness. We aspire to mirror that design in Link Engine: build systems the way the universe is built, where the simplest units compose into boundless complexity not through internal awareness, but through external laws acting on intrinsic characteristics. **Nothing is fundamental. Everything is composition.**

The universe works because its parts don't know about each other. A quark just *is* what it is — it has color charge, spin, mass. It doesn't have a `BeConfinedByTheStrongForce()` method. The strong force is an external law that acts on quarks through their observable characteristics. The same at every level: electrons don't know about chemistry, atoms don't know about biology, cells don't know about consciousness. The parts don't change to accommodate the laws; the laws operate on what the parts already are. Everything that exists is nothing more than simple parts composed together under external laws — and this holds true at every scale of reality.

**This is how we build Link Engine.** Every decision — folder structure, class design, field choices, module boundaries, system interactions — must follow this principle:

- **Every unit is an atom.** A component, a system, a module, a file, a folder — each one just *is* what it is. It has its own characteristics and nothing more. It doesn't know who observes it, who uses it, or what larger structure it belongs to.
- **Interaction is external.** Atoms don't reach into each other. Systems (external laws) operate on atoms through their public characteristics. The editor observes components — the components don't know the editor exists. Physics acts on rigid bodies — the rigid body doesn't know about the physics system.
- **Composition is external.** Complex things are just combinations of atoms under external laws. A GameObject is atoms (components) composed together. A Scene is atoms (GameObjects) composed together. The atoms at each level don't care about the level above.
- **Characteristics are intrinsic, not injected.** A field belongs on a class because it's an intrinsic characteristic of that atom — not because some external system needs it there. If a field only exists to serve an external system, it doesn't belong on the atom.
- **This applies at every scale — there is no special level.** Quark → nucleon → atom → molecule → cell → organism → ecosystem. Field → class → component → module → subsystem → engine. The principle is identical at every level because no level is more "fundamental" than another. A component is composed of fields the same way an atom is composed of subatomic particles. Neither is a hard object — both are compositions under external laws. No exceptions.

- **Atoms are small.** If a class has many fields or many methods, it is likely not an atom — it is a molecule masquerading as one. A true atom has only the few intrinsic characteristics that define *what it is*. Multiple fields doing different jobs, or multiple methods serving different concerns, are a signal to decompose further. The test: *"Does every field and method on this class describe a single, cohesive aspect of what this thing intrinsically is?"* If not, split it into smaller atoms composed externally.

**The test:** *"If I delete system X entirely, does this atom's code change at all?"* If yes, the atom knows too much.

### 🧹 Clean Code Principle
*(A direct consequence of the Universal Principle applied at the code level — functions, methods, and control flow.)*

> *"Functions should do one thing. They should do it well. They should do it only."*
> — Robert C. Martin, *Clean Code*

The Universal Principle says every unit is an atom. This applies not just to classes and modules, but to **every function and method.** A function that sets up a dockspace, draws a menu bar, renders a hierarchy panel, and builds an inspector is not an atom — it is a universe crammed into a single name. The same decomposition that turns a monolithic GameObject into composed Components must turn a monolithic function into composed method calls.

**Non-negotiable rules:**

- **Functions do one thing.** The test: *"Can I extract another function from this with a name that is not merely a restatement of its implementation?"* If yes, extract it. Each logical block of code — each "paragraph" of thought — should be its own method with a name that states its intent.
- **Functions are as small as possible.** Target **1–10 lines**. The ideal function is 3–5 lines of meaningful work. If a function exceeds 10 lines, extract aggressively. If it exceeds 20 lines, it almost certainly violates "do one thing." A function with fewer lines is *always* preferred over a longer one, as long as the extracted pieces have meaningful names.
- **One level of abstraction per function.** Never mix high-level orchestration (`DrawHierarchyPanel()`) with low-level details (`ImGui::TreeNodeEx(...)`) in the same function. High-level functions call mid-level functions, which call low-level functions. Each reads like prose at its own level.
- **The Step-Down Rule.** Functions are ordered caller-above-callee within a file. The file reads top-down: the public/high-level entry point at the top, the lowest-level helpers at the bottom. Like a newspaper — headline first, details deeper.
- **Names reveal intent.** Function names are **verb phrases** that say *what* the function does, not *how*: `DrawInspectorPanel()` not `DoStuff()`. Variable names answer why they exist: `elapsedTimeInDays` not `d`. If a name needs a comment to explain it, the name is wrong.
- **Eliminate comments by writing self-documenting code.** Rename variables and extract methods until the code speaks for itself. Keep comments only for **"why"** decisions that the code cannot express (e.g., *"We use void* here to avoid leaking SDL types into the header"*). Never comment *what* the code does — that is the code's job.
- **No section comments.** If you feel the need to write `// --- Hierarchy Panel ---` to separate a block, that block should be a function named `DrawHierarchyPanel()`. Section markers are a symptom of a function doing too many things.
- **DRY at the function level.** If the same logic appears in multiple places, extract it. But do not extract prematurely — wait until duplication actually exists.
- **Minimal arguments.** 0–2 arguments is ideal. 3 is a warning. 4+ requires justification. Group related parameters into structs.
- **Command-Query Separation.** A function either *does something* (command) or *answers something* (query), not both.

**The test:** After refactoring, the top-level function should read like **prose** — a sequence of well-named calls that describe the algorithm at one level of abstraction:

```cpp
void Editor::BeginFrame() {
    BeginImGuiFrame();
    DrawDockSpace();
    DrawHierarchyPanel();
    DrawInspectorPanel();
    DrawViewportPanel();
}
```

Each called function handles its own level of detail internally. The reader understands the structure without scrolling.

**This is not optional.** Every code change — new code or modified code — must follow these rules. When touching existing code that violates them, refactor it as part of the change. Clean code is not a luxury; it is how atoms are built.

### 🔌 Platform Adapter Principle
*(A direct consequence of the Universal Principle applied to platform dependencies.)*

- **Atoms must express characteristics in engine-owned types, never platform types.** A component's color is intrinsic, but `SDL_Color` ties it to a specific backend. Use engine types (`Color`, `KeyCode`, `Vector2`, etc.) everywhere above the platform boundary.
- **One adapter boundary translates engine types ↔ platform types.** Today that boundary lives inside each system's `.cpp` file (e.g., `RenderSystem` converts `Color → SDL_Color`). When the engine matures (M18+), these converge into a formal Platform Abstraction Layer — but the principle applies now: platform types never leak above the boundary.
- **Swapping the backend = swapping the adapter.** If SDL is replaced by Vulkan/DirectX, only the adapter layer changes. Every atom, system, and game-level file above it is untouched.
- **The test:** *"If I replace SDL with a completely different library, does this atom's header change?"* If yes, a platform type has leaked into the atom.

---

## 🏗 Modular & Reusable Architecture

### Core Principles
*(All of these are consequences of the Universal Principle above.)*

- **High Cohesion, Low Coupling:** Each module (Renderer, Input, Time, Physics, Audio) must have a single responsibility and minimal dependencies on other modules.
- **Composition Over Inheritance:** Prefer combining small, focused components rather than building deep class hierarchies. This leads naturally toward an Entity-Component-System (ECS) pattern as the engine matures.
- **Abstraction Layers:** Use interfaces/abstract base classes to separate game logic from platform-specific code (e.g., an `IRenderer` interface with an `SDLRenderer` implementation). This allows swapping backends (SDL → Vulkan/DirectX) without rewriting game code. See the **Platform Adapter Principle** above — engine-owned types are the contract; adapters translate at the boundary.
- **Layered Architecture** (inspired by Jason Gregory's *Game Engine Architecture*):
  1. **Foundation Layer** — Memory, math utilities, containers
  2. **Core Systems** — Game loop, time, input, resource management
  3. **Engine Subsystems** — Rendering, collision/physics, audio, animation
  4. **Gameplay Foundation** — Entity/object model, event system, scene management
  5. **Game Layer** — Game-specific logic (Pong, etc.)
- **Clean Separation:** Engine code (`engine/`) must never reference game-specific code (`game/`). The game depends on the engine, never the reverse.

### When to Refactor Into Modules
- When you copy-paste similar logic between two places → extract into engine.
- When a single file exceeds ~200–300 lines → split by responsibility.
- When a concrete dependency (e.g., SDL) leaks into game logic → wrap behind an interface.
- **But not before the code actually exists and works.** Write it inline first, then promote.

---

## 📚 Game Programming Patterns Reference

Key patterns from Robert Nystrom's *Game Programming Patterns* to apply **when the need arises** (never preemptively):

| Pattern | Use When |
|---|---|
| **Game Loop** | ✅ Already in use — core frame loop |
| **Update Method** | Each game object needs its own per-frame `update()` |
| **Component** | Entity behavior becomes complex; avoid deep inheritance |
| **Observer** | Systems need to react to events without tight coupling |
| **Command** | Input remapping, undo/redo, action queues |
| **State** | Objects have distinct behavioral modes (menu, playing, paused) |
| **Double Buffer** | ✅ Already in use — SDL's present/swap |
| **Object Pool** | Frequent allocation/deallocation of similar objects (bullets, particles) |
| **Service Locator** | Global access to a system without hard-coding the concrete class |
| **Spatial Partition** | Collision detection becomes a performance bottleneck |
| **Data Locality** | Performance tuning — keep hot data contiguous in memory |
| **Dirty Flag** | Avoid redundant expensive recalculations |

### Recommended Reading
- 📖 **Clean Code: A Handbook of Agile Software Craftsmanship** — Robert C. Martin (function design, naming, code organization — the bible of readable code)
- 📖 **Game Programming Patterns** — Robert Nystrom ([free online](https://gameprogrammingpatterns.com/))
- 📖 **Game Engine Architecture** — Jason Gregory (layered subsystem design, C++ performance)

---

## ⚙️ C++ Best Practices

- **RAII:** Manage SDL resources (`SDL_Window*`, `SDL_Renderer*`, textures) with smart pointers or custom RAII wrappers to prevent leaks.
- **Prefer `const`:** Mark variables, parameters, and methods `const` wherever possible.
- **Use STL Wisely:** `std::vector` for dynamic arrays, `std::unordered_map` for lookups. Avoid unnecessary heap allocations in the game loop.
- **Minimize Raw Pointers:** Use `std::unique_ptr` / `std::shared_ptr` for ownership. Raw pointers only for non-owning references.
- **Avoid Global State:** Use dependency injection or Service Locator pattern instead of global variables and singletons.
- **Consistent Naming:** `PascalCase` for types/classes, `camelCase` for variables/functions, `UPPER_SNAKE_CASE` for constants.
- **`#pragma once`:** Prevent double-inclusion in all header files.
- **Forward Declarations:** Prefer forward declarations over `#include` in headers to reduce compile times.

---

## 🔬 Research & Standards
- **Mandatory Research:** Before implementing any significant feature, architectural change, or design decision, research current **industry standards and best practices** across all relevant disciplines.
- **Evidence-Based Decisions:** All proposals must be backed by documented research — citing how professional engines (Unity, Unreal, Godot, Pearl Abyss BlackSpace, etc.) solve the same problem.
- **Cross-Discipline Awareness:** Research must span all relevant fields — engine architecture, rendering, UI/UX, serialization, tooling, performance engineering, build systems, and developer experience.
- **Present Findings:** When proposing a new library, pattern, or architectural direction, present the alternatives considered, the trade-offs, and the rationale for the chosen approach.
- **Research-Backed Alternatives:** When presenting options or solutions — especially for architecture, design patterns, libraries, or problems the industry has already solved well — every option must be grounded in real research: how professional engines handle it, what libraries exist, what the documented trade-offs are. Never present options based on generic reasoning alone. If the problem is well-solved in the industry, say so and show what the proven solutions are.
- **Stay Current:** Prefer solutions and patterns from 2023–2025+ over outdated approaches.

---

## 📝 Progress Tracking
- **Maintain `progress.md`:** Update after every successful step.
- **Bullet Points:** Use clear bullet points to describe exactly what was accomplished.
- **Verification:** Mark steps as verified once they have been seen working on the user's machine.

---

## 🤝 Collaboration
- **User Verification:** The user must confirm that each small milestone works before the next is attempted.
- **No Large Scopes:** If a task feels too big, break it down further.
- **Explain the Code:** After making code changes or proposing minor steps, always explain *why* those changes are needed — what the new code does, why it is there, and why specific parameters or functions were used, so the user can fully understand the implementation.
- **Present Alternatives:** When proposing a solution, always present multiple options/approaches with their trade-offs. Let the user choose the direction rather than committing to a single approach. Even for small steps, briefly mention alternative ways to accomplish the task.

### 📋 Output Formats

**When proposing the next step (before implementation):**
- Present options in a table format with columns for key differences (e.g., name, pros, cons, platform support, type).
- Each option gets a short description and trade-off summary below the table.
- End with a clear **Recommendation** stating which option best satisfies both the Universal Principle and performance, and why.

**When reporting completed work (after implementation):**
Use this structure:
```
## Step X.Y — What was done

### Code changes
1. **`path/to/file`** — one-line description of what changed and why.
2. **`path/to/file`** — ...
(list every file touched, grouped logically)

### MD file updates
- **`milestones.md`** — what was marked/added/renumbered.
- **`progress.md`** — what was logged.
- **`ARCHITECTURE.md`** — what was added (if applicable).

### What to verify
1. Step-by-step instructions for the user to test the change.
```
This format gives a scannable summary of the work, makes it easy to review before committing, and clearly tells the user what to test next.
