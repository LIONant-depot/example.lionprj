# example.lionprj - the xLION example project

The project the [xLION](https://github.com/LIONant-depot/xLION) editor opens when it is started without a project. It shows how a
game is put together in xLION: assets, prefabs, physics, a script module and a level you can play.

* **Getting it:** you normally do not clone it yourself. Configuring xLION with CMake clones it next to the engine
  (`xLION/example.lionprj`) and runs its `Install.bat`, which clones and builds the asset compilers (`Cache/Plugins`) and the
  libraries they use (`Cache/dependencies`). See xLION's `documentation/getting_started.md`.
* **Opening it:** start the editor (`xLION.exe`); with no project named it opens this one. The first open compiles every asset
  into `Cache/`, which takes a while; later opens only compile what changed.
* **What is in it:** a showcase the editor opens first, five lessons, four zoos, two gyms and one small game (Soccer) -
  the table below. Everything is made of the engine's own components: open any Level and select anything to see how it is made.
* **Assets:** only assets anyone may use (public domain, an open font licence, or LIONant's own under MIT). Each one is listed,
  with its source and licence, in [ASSETS_LICENSES.md](ASSETS_LICENSES.md).

## Where to start

The editor opens the **Showcase** when it opens this project (`Project.config/Editor.config.txt`, `StartLevel`). The others are in the
Asset Browser; double-click a Level to open it, press **Play** (F5) to run it, **Stop** to go back to how it was.

| Folder | Level | What it shows |
| --- | --- | --- |
| `Showcase` | **Showcase** | A sunset gallery: physically based materials, global illumination, reflections; on Play a wrecking ball smashes a pyramid of crates. |
| `Tutorials` | **Lesson 1 - A Lit Scene** | Moving the camera, the sun, the sky, point and spot lights, shadows and bounced light (GI); a ball rolls through on Play. |
| `Tutorials` | **Lesson 2 - Physics** | Dynamic bodies, colliders and physics materials: ice against a rough ramp, a bouncy pad, a row of dominoes. |
| `Tutorials` | **Lesson 3 - A Small Script** | A script module of 40 lines of C++ (`Lesson3Spinners`): a component (`Spinner`), a system that turns and floats what has it; edit it, Play again. |
| `Tutorials` | **Lesson 4 - Prefabs and Materials** | A `Lantern` prefab (a post, a globe, a light), its instances, an override on one, a variant (`Blue Lantern`); material instances. |
| `Tutorials` | **Lesson 5 - An Animated Character** | The xLION Humanoid plays ten clips made for another skeleton (Quaternius' CC0 Universal Animation Library), imported through a `Retarget` into an Anim Package. In Play, walk the player (W A S D, Shift runs): the humanoid follows its capsule (`Animation/FollowParent`) and motion matching picks idle, walk, jog or sprint. |
| `Zoos` | **Material Zoo** | Roughness and metal sweeps and every material instance of the project, side by side. |
| `Zoos` | **Light Zoo** | At night: coloured point lights, spot lights (inner and outer angle), point-light shadows, an emissive panel lighting its corner. |
| `Zoos` | **Physics Zoo** | Joints: pendulums (spherical), a motor (revolute), a lift (prismatic with limits), springs, a weld that breaks; mass. |
| `Zoos` | **Text Zoo** | The Text component: orientation, alignment, wrapping, size (world and screen), depth, opacity. |
| `Gyms` | **Physics Gym** | A sandbox: a brick wall of 84 bodies, bowling, a seesaw, a ball run and a tower. In Play, B fires a box at the mouse and H drags a body. |
| `Gyms` | **Player Gym** | Walk a character (W A S D, Shift, Space, C) with a camera that follows it (`CameraFollow`): steps, slopes, stairs, a moving platform, a turntable, crates to push, ice, jumps, a low roof. |
| `Soccer` | **Soccer** | A complete small game (below). |

In Play: hold the right mouse button and move to look, W A S D to fly while it is held, the wheel to zoom.

## Soccer: a small game made with the editor

Open the **Soccer** level (`Soccer/Levels/Soccer`) in the Level Editor and press Play: five-a-side, Blue against Red, two goalkeepers and a dark grey referee.
Players pass the ball, shoot, and the team that scores jumps (the referee too). The scoreboard is two bars beside the pitch (Blue and Red) that grow with
every goal. The default camera is too close: orbit out, or `SetCamera -Distance 26 -Pitch -55 -Target 0,0,0` on the pipe (a negative pitch looks from above).

What is in the `Soccer` folder, and why:

| Folder | What it holds |
| --- | --- |
| `Scripts/SoccerGame` | The script module: components (`SoccerMatch`, `SoccerBall`, `SoccerPlayer`, `SoccerReferee`, `SoccerIdentity`, `SoccerShadow`, `SoccerScoreBar`) and one system for each job (players, ball and rules, referee, shadows, scoreboard). The editor compiles it into `Game.dll`; edit a file and press Play, the game rebuilds and reloads. |
| `Prefabs` | `Player Blue`, `Player Red`, `Keeper Blue`, `Keeper Red`, `Referee`, `Ball`, `Shadow`: the pieces the scene is made of. |
| `Materials` | Two physics materials: `Ball Material` (bounces a little) and `Player Material` (slides, so a force moves a player the way it should). |
| `Scenes/Pitch`, `Levels/Soccer` | The pitch, the lines, the goals, the walls, the scoreboard and the teams (folders `Blue Team`, `Red Team`, `Shadows`, `Walls`). |

How it uses the engine:

* **Physics**: the ball is a `PhysicsDynamics` body (0.45 kg) with a sphere collider; the players are dynamic capsules (75 kg, `Constraints/Rotation` locked so they stay
  upright); the floor, the posts and the walls are static colliders. Nothing is moved by hand: a player runs by being pushed (`F = m * a`, at most 9 m/s2 and 700 N,
  never above his top speed) and a kick is one capped force on the ball. The systems that push run in fixed steps of 1/60 s, the same step the physics takes.
* **Connectors**: the Physics system has two connectors, "Before Step" and "After Step", that run once for every fixed step. `Soccer Players` and `Soccer Referee` are connected to "Before Step" (see the System Registry; the data is in `Project.config/SystemOrder.config.txt`), so each physics step is preceded by one step of the people.
* **Game time**: the systems read the time from the game they belong to (`xlioncore::game::From(GameMgr)->m_Time`): the fixed steps that are due (the physics and the people move in them) and the scaled `Dt` that the clock of the match (kickoff, goal pause, celebration) uses. The speed slider next to Play (0.25x to 3x) scales both.
* **Shadows**: flat dark discs under every person and the ball (`SoccerShadow`); the primitive has no transparency yet, so they are the grass colour, darkened.

The module lives in `Descriptors/ScriptModule`; `Project.config/Script.config.txt` lists it. Notes for whoever changes the game are at the top of each `soccer_*.h`.
