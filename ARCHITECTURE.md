# Link Engine — How It All Works

> This document walks through the engine by answering "what happens when...?" for each major scenario. Read it top-to-bottom to understand the full system, or jump to a specific scenario when you need a refresher.

---

## What happens when the application starts?

`main.cpp` creates an `Application` and calls `Run()`. That's it — main is just the entry point.

The `Application` constructor calls `InitializeSystems()`, which boots every engine system in dependency order:

1. **SDL_Init** — initializes the SDL library (video + audio subsystems).
2. **Window::Init** — creates the SDL_Window (the OS window you see on screen).
3. **Renderer::Init** — creates the SDL_Renderer attached to that window (the thing that actually draws pixels).
4. **Time::Init** — records the initial tick count so delta time starts at zero.
5. **Input::Init** — grabs a pointer to SDL's keyboard state array.
6. **Audio::Initialize** — opens the audio device via SDL_mixer.
7. **Editor::Init** — creates the ImGui context, enables docking, and hooks ImGui into the SDL window and renderer.
8. **Reflection::Init** — registers every component type's properties, display names, and factories into the reflection registry. This is the only place that knows about all component types — it's the "dictionary" the editor reads from.

If any system fails to initialize, `InitializeSystems()` returns false and the application won't run.

After construction, `main.cpp` calls `SceneManager::ChangeScene()` with an empty `Scene`. The editor launches with a blank canvas — the user creates or opens a project via the File menu.

---

## What happens during one frame?

`Application::Run()` is a while-loop. Each iteration is one frame. The loop body calls three methods — `PollEvents()`, `UpdateSystems()`, `RenderFrame()` — each handling one phase:

**1. PollEvents().** SDL collects OS events (keyboard, mouse, window close). This method loops through them and does two things with each event:
- Passes it to `Editor::ProcessEvent()` so ImGui can track mouse clicks and keyboard input for its UI.
- Checks if it's `SDL_QUIT` (user clicked the X button) to stop the loop.

**2. UpdateSystems().** `Input::Update()` snapshots the current keyboard state. `Time::Update()` calculates how many seconds passed since last frame (delta time). If the editor is in Play mode, `SceneManager::Update(deltaTime)` runs. This calls the active scene's `Update()` method, which does three things in order:
- Removes any GameObjects that were marked dead (`.Destroy()` was called last frame).
- Runs `MovementSystem::Update()` — the system that finds every GameObject with a RigidBody + Transform and applies `position += velocity * deltaTime`. This is why the ball moves.
- Calls the scene's `OnUpdate()` — this is where game-specific logic runs (e.g., input handling, collisions, scoring). For an empty editor scene, this is a no-op.

**3. RenderFrame().** Handles the entire draw phase in two stages:
- `RenderSceneToTexture()` — switches the render target to an off-screen `SDL_Texture`, clears it to black, and renders the game scene into it (RenderSystem draws all BoxRenderer + Transform objects, scene's `OnRender()` draws any custom overlays). Then the render target is switched back to the backbuffer. The game scene now lives inside a texture.
- `RenderEditorToScreen()` — clears the backbuffer to dark gray, then draws all ImGui panels (Hierarchy, Inspector, Viewport). The Viewport panel displays the scene texture via `ImGui::Image()`, scaled to fit with aspect ratio preserved and centered. The Viewport uses `NoScrollbar` to ensure `GetContentRegionAvail()` returns the actual visible panel size, not scrollable content size.
- `Renderer::Present()` flips the backbuffer to the screen. You see the editor with the game scene inside the Viewport panel.

---

## What happens when you click Play / Stop?

The editor has a `Play` / `Stop` button in the menu bar. Clicking it toggles `Editor::s_Mode` between `Edit` and `Play`.

In `Application::Run()`, the game update is guarded by `if (Editor::IsPlaying())`. So:
- **Edit mode:** The scene renders (you see paddles and ball) but nothing moves. Input doesn't affect the game. You can click objects and edit properties.
- **Play mode:** `SceneManager::Update()` runs every frame. The ball moves, paddles respond to keyboard input, collisions happen.

Rendering always happens regardless of mode — you always see the scene.

---

## What happens when a GameObject is created in the editor?

You click the "+" button in the Hierarchy panel. Here's the chain:

1. `DrawHierarchyToolbar()` detects the button click.
2. It creates a `std::make_unique<GameObject>()`. The GameObject constructor automatically adds a `TransformComponent` (every object has a position).
3. It generates a unique name ("GameObject (1)", "GameObject (2)", etc.) so there are no duplicates.
4. It auto-selects the new object (so the Inspector immediately shows its properties).
5. It calls `scene->AddGameObject(std::move(obj))` — the scene takes ownership.

The new object is now in the scene's list. Next frame, `RenderSystem` will try to draw it — but since it has no `BoxRendererComponent`, nothing renders. It exists but is invisible until you add a renderer.

---

## What happens when you add a component?

You click "Add Component" in the Inspector. A popup lists all registered component types (Box Renderer, Rigid Body, Box Collider). You click one.

1. `DrawAddComponentButton()` gets the list from `Reflection::GetComponentFactories()`. Each factory is a struct with a name, a create function, and an exists-check function.
2. When you click a factory's name, it calls `factory.create(object)`.
3. That lambda calls `object->AddComponent<BoxRendererComponent>()` (or whichever type).
4. Inside `AddComponent<T>()`: a new component is heap-allocated, its owner is set to this GameObject, `Init()` is called, and it's stored in two places:
   - The ownership vector (`m_Components`) — keeps it alive.
   - The type-indexed array (`m_ByType[typeID]`) — enables O(1) lookup later.
5. The component now exists on the object. Next frame, if it's a BoxRenderer, the RenderSystem will find it and draw a rectangle.

Components that already exist are shown grayed out — the architecture only supports one of each type per GameObject (single slot per type ID).

---

## What happens when you edit a property in the Inspector?

You drag a slider to change a paddle's X position. Here's how that works:

1. `DrawComponentInspector()` iterates the selected object's components.
2. For each component, it calls `Reflection::GetProperties(comp)`. This returns a list of `PropertyDescriptor` structs — each one has a name, a type (Float, Int, Vector2, Color), and a `void*` pointer directly to the data inside the component.
3. `DrawPropertyWidget()` renders the appropriate ImGui widget (DragFloat for floats, ColorEdit4 for colors, etc.).
4. When you drag the slider, ImGui writes the new value through that `void*` pointer — **directly into the component's memory**. There's no setter, no event, no notification. The data just changes.
5. Next frame, when `RenderSystem::Render()` reads that component's position to draw it, it reads the new value. The paddle appears at the new position.

This is why editing is "live" — there's no apply button. The pointer goes straight into the data, and systems read that data every frame.

---

## What happens when a scene is changed?

`SceneManager::ChangeScene(std::make_unique<Scene>())`:

1. The new scene is stored as `s_NextScene`.
2. On the next frame, `ProcessPendingSceneChange()` runs: if there's a current scene, it calls `OnExit()` and destroys it, then moves the new scene into `s_CurrentScene` and calls `OnEnter()`.
3. The scene is now active. Next frame, the game loop processes it.

---

## How does the Reflection system work without components knowing?

This is the key architectural trick. Components are "atoms" — they just hold data. They don't include `Reflection.h`, don't implement any reflection interface, don't even know reflection exists.

`Reflection::Init()` (in `Reflection.cpp`) is the one file that includes all component headers. For each component type, it registers:
- **Properties:** A lambda that takes a `Component*`, casts it to the concrete type, and builds a list of `PropertyDescriptor` structs pointing at its fields.
- **Display name:** "Transform", "Box Renderer", etc.
- **Factory:** A lambda that can create an instance and add it to a GameObject.

When the editor needs to inspect a component, it calls `Reflection::GetProperties(comp)`. The reflection system uses `typeid(*comp)` to find the right lambda, calls it, and returns the property list. The component was never modified — reflection just reads its public fields from outside.

**The test:** If you delete `Reflection.cpp` entirely, no component's code changes. They compile fine without it.

---

## How does serialization work?

Serialization is another external law — it reads and writes component data without components knowing. The `Serializer` class (`engine/ecs/Serializer.h`) uses the same Reflection property descriptors that the editor Inspector uses.

**Serializing a GameObject:** `Serializer::SerializeGameObject(obj)` produces JSON like:
```json
{
  "name": "Paddle 1",
  "components": [
    {
      "type": "TransformComponent",
      "properties": { "position": {"x": 20, "y": 250}, "scale": {"x": 1, "y": 1}, "rotation": 0 }
    },
    {
      "type": "BoxRendererComponent",
      "properties": { "width": 15, "height": 100, "color": {"r": 255, "g": 255, "b": 255, "a": 255} }
    }
  ]
}
```

The flow: iterate the object's components → for each, get its type name from `ComponentRegistry::GetTypeName()` and its properties from `Reflection::GetProperties()` → write each property to JSON based on its `PropertyType`.

**Deserializing a GameObject:** `Serializer::DeserializeGameObject(json, obj)` reads the JSON and recreates the object. For each component entry, it reads the `"type"` string, calls `ComponentRegistry::Create(typeName, obj)` to instantiate it, then writes the property values back through the Reflection descriptors. `TransformComponent` is handled specially — since every GameObject already has one, deserialization writes into the existing instance rather than creating a duplicate.

**Saving/loading a scene:** `Serializer::SaveScene(scene, filePath)` iterates the scene's GameObjects, serializes each one, and writes the resulting JSON array to a file. `Serializer::LoadScene(scene, filePath)` reads that file, creates new GameObjects, deserializes their components, and adds them to the scene. The Scene never includes `Serializer.h` — it's observed and populated from outside, same as how the Reflection system observes components.

**Editor File menu:** The editor's File menu (New Scene, Save Scene, Open Scene) uses `tinyfiledialogs` to show native OS file dialogs. **New Scene** calls `Scene::Clear()` to remove all GameObjects. **Save Scene** opens a save dialog, then calls `Serializer::SaveScene()`. **Open Scene** opens an open dialog, clears the scene, then calls `Serializer::LoadScene()`. The editor clears its selection pointer before clearing/loading to avoid dangling references. `tinyfiledialogs` is cross-platform (Windows/macOS/Linux native dialogs) — no platform-specific code in the Editor.

The Serializer is itself built atomically — each function does one thing at one level of abstraction: `SaveScene` calls `SerializeScene` then writes to disk. `SerializeScene` loops and calls `SerializeGameObject`. `SerializeGameObject` loops and calls `SerializeComponent`. Laws are atoms too.

**The test:** If you delete `Serializer.cpp`, no component's code changes. No Scene code changes. Components and Scenes don't know they can be serialized.

## How does the Project system work?

A **project** is a directory with a `.linkproject` JSON file at its root. The `Project` class (`engine/app/Project.h`) is a pure data atom — it stores the project's name, directory path, and default scene path. It has no file I/O logic and no awareness of who reads or writes it.

The `.linkproject` file format:
```json
{
  "name": "MyGame",
  "engineVersion": "1.0",
  "defaultScene": "scenes/main.json"
}
```

**Creating a project:** `Serializer::CreateProject(directory, name)` creates a `scenes/` subfolder, sets the Project state, and writes the `.linkproject` file.

**Opening a project:** `Serializer::LoadProject(filePath)` reads the `.linkproject` JSON, sets the Project state (name, directory, defaultScene).

**Editor integration:** The editor tracks the current scene's file path in `Editor::s_CurrentScenePath` — this is editor state, not part of the Scene atom. The full project lifecycle:
- **File → New Project** — folder picker + name dialog → creates `.linkproject`, `scenes/` directory, and an empty `scenes/scene.json` as the default scene. No extra dialogs.
- **File → Open Project** — picks a `.linkproject` file → loads project state → auto-loads the `defaultScene` if it exists on disk.
- **File → Save Project** — auto-saves the current scene silently (or prompts via Save Scene As if no path yet), computes the relative scene path, stores it as `defaultScene` in `.linkproject`, saves the project file.
- **File → Save Scene** — saves silently if the scene has a known path, prompts if not.
- **File → Save Scene As** — always prompts with a dialog.
- **File → Open Scene** — picks a scene file, remembers the path.
- **File → New Scene** — clears all objects and forgets the current scene path.

When a project is open, scene dialogs default to `<project>/scenes/`. The window title bar shows "Link Engine - ProjectName".

**The test:** If you delete `Project.h`, no component, no scene, and no serializer code changes (only `Editor.cpp` and `Serializer.cpp` reference it). The Project is a pure atom observed by external laws.

---

## What's the difference between a System and a Scene's OnUpdate?

Both are "external laws" that act on components. The difference is scope:

- **Systems** (RenderSystem, MovementSystem) are generic — they operate on ALL GameObjects in ANY scene. MovementSystem applies velocity to position for every RigidBody, regardless of whether it's Pong or Breakout or anything else. They're engine-level laws.

- **OnUpdate** in a scene is game-specific law. A game scene's OnUpdate could handle input, collision response, and scoring — logic that only makes sense for that game. A different game would have completely different OnUpdate logic but the same Systems. (Currently, games are built through the editor using the component system and saved as scene JSON files.)

Think of it as: Systems are physics (gravity applies everywhere), OnUpdate is the rules of a specific sport.
