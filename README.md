# PathWars: Multi‑Agent Strategy Game

Real‑time strategy simulation where autonomous robots compete for goals on a dynamic hex/square grid. Core features:
- C++20 + Qt6 (Core, WebSockets)
- D* Lite for real‑time replanning; Conflict‑Based Search (CBS) for multi‑agent deconfliction
- Basic physics (kinematics, collision response), agent comms
- WebSocket server for multiplayer spectators + simple web viewer

## Build (Linux/macOS/WSL)
1. Install Qt6 (Core, WebSockets) e.g. `sudo apt install qt6-base-dev qt6-websockets-dev`
2. Build:
```bash
mkdir -p build && cd build
cmake ..
cmake --build . -j
```
3. Run server:
```bash
./pathwars --port 12345 --width 40 --height 25 --grid square
```
4. Open the viewer: open `viewer/index.html` in a browser (or serve via any static server). It connects to `ws://localhost:12345`.

## Protocol (JSON over WebSocket)
Server → Client (examples):
- `{"type":"state","tick":42,"agents":[{"id":0,"x":10,"y":5,"vx":0.2,"vy":0.0}],"goals":[{"x":30,"y":10}]}`
- `{"type":"score","scores":{"blue":3,"red":2}}`
Client → Server:
- `{"type":"join","name":"Spectator-1"}`
- `{"type":"command","agent":0,"goal":{"x":12,"y":8}}`

## Layout
- `include/` headers
- `src/` implementations
- `viewer/` lightweight canvas viewer
- `tests/` minimal sanity test

This is a functional skeleton ready for expansion. Algorithms have correct interfaces and a simple baseline implementation to compile and run; refine heuristics and constraints as needed.
