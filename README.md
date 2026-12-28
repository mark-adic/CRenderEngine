# Rotating Cube

A little 3D playground written in C with SDL3. A cube spins in front of you, surrounded by a huge field of dots, and you can fly around the whole thing. The 3D work is done by the project’s own code, with SDL drawing the 2D points and lines.

## Controls

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move forward, left, back, right |
| `Space` / `Left Shift` | Move up / down |
| Arrow keys | Look around |
| `1` / `2` | Narrow / widen the field of view |
| `P` | Show camera info |

## How it works

Each frame, the program:

- **Draws the cube**, turned a tiny bit further around its vertical axis than last time.
- **Draws the dots**, a 50 × 50 × 50 grid (125,000 points), skipping any the camera can’t see.
- **Flattens 3D into 2D** by projecting each visible point onto the screen and centring the result.
- **Reads your keyboard** and moves, turns or zooms the camera to match.
- **Paces itself** with a short delay when frames finish quickly.
- **Shows the frame time** in the top-left corner, then presents the picture.

## Building

You’ll need a C compiler, SDL3, and the project’s `Utils3d.c` and `Camera.c` in the same folder. Those two are `#include`d directly, so you only compile the main file (called `main.c` here):

```sh
cc main.c -o cube $(pkg-config --cflags --libs sdl3) -lm
./cube
```
