# Animated City Scene (OpenGL / GLUT)

A 2D animated riverside city built with C++, OpenGL and GLUT as a Computer Graphics course project. The scene has moving traffic, sailing boats, drifting clouds, a day/night mode and a rain effect.

## Screenshots

### Day Mode

![City scene in day mode](cgprojectanimation/ss/day.png)

### Night Mode

![City scene in night mode](cgprojectanimation/ss/night.png)

## Features

- **Day and night modes:** sun and blue sky by day; moon, stars, lit windows, glowing lampposts and a darkened overlay by night
- **Traffic:** four cars and two buses moving in both directions, with adjustable speed
- **River:** three boats with mouse-controlled speed
- **Weather:** toggleable rain
- **Ambient animation:** drifting clouds and swaying tree leaves
- **Scenery:** buildings, roads, lampposts, trees, bushes and a sandy riverbank

## Controls

| Input | Action |
|---|---|
| `d` | Day mode |
| `n` | Night mode |
| `r` | Toggle rain |
| `w` | Speed up cars and buses |
| `e` | Slow down cars and buses |
| `s` | Stop cars and buses |
| `a` | Reset cars and buses to default speed |
| Left click | Speed up boats |
| Right click | Slow down boats (down to a stop) |

Keys are case-sensitive, so make sure Caps Lock is off.

## Getting Started

### Requirements

- Windows
- A MinGW-w64 GCC compiler
- [freeglut](https://freeglut.sourceforge.net/)
- [Code::Blocks](https://www.codeblocks.org/) (optional)

### Clone the repository

```bash
git clone https://github.com/afsanabidanik/Computer-Graphics-Project-P-Fall-2027-.git
cd Computer-Graphics-Project-P-Fall-2027-/cgprojectanimation
```

### Option 1: Code::Blocks

1. Open `cgprojectanimation.cbp`.
2. The project file points to `D:/CodeBlocks/MinGW/...`. If your installation is elsewhere, update the paths under **Project → Build options → Search directories**, and the execution working directory under **Project → Properties → Build targets**.
3. Press **F9** to build and run.

### Option 2: Command line

```bash
g++ main.cpp -o cityscene -lfreeglut -lopengl32 -lglu32 -lwinmm -lgdi32
./cityscene
```

If the program reports a missing `freeglut.dll`, copy the DLL next to the executable or add its folder to your `PATH`.

## Project Structure

```
├── README.md
├── screenshots/
│   ├── day.png
│   └── night.png
└── cgprojectanimation/
    ├── main.cpp                  # All drawing, animation and input code
    └── cgprojectanimation.cbp    # Code::Blocks project file
```

## How It Works

- Shapes are drawn with OpenGL primitives (`GL_QUADS`, `GL_POLYGON`, `GL_LINES`, `GL_POINTS`); circles are approximated with 200-sided polygons.
- Reusable functions such as `drawCar()`, `drawBuilding()` and `drawTree()` are placed around the scene using translation and rotation.
- A `glutTimerFunc` callback updates the animation every 50 ms.
- The night scene applies a semi-transparent blue layer using alpha blending.

## Known Limitations

- Pressing `e` repeatedly makes the cars and buses reverse. They do not wrap around in that direction, so they can leave the screen. Press `a` to restore forward motion and wait for them to return.

## Author

[afsanabidanik](https://github.com/afsanabidanik)
