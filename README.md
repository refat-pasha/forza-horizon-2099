# Forza Horizon-99 🚗💨

**An Interactive 2D Car Racing Game** built with **C++ & OpenGL (FreeGLUT)**  
**CSE422: Computer Graphics Lab** | **Daffodil International University** | **Spring 2026**

A fast-paced top-down endless runner where you control a red sports car and dodge oncoming enemy traffic on a three-lane highway.

---

## 🎮 Features

- Smooth lane-based movement with realistic tilt animation
- Infinite scrolling road with DDA-animated dashed lane markings
- Three enemy cars with progressive difficulty across 5 levels
- Real-time collision system with lives and invincibility frames
- Particle explosion system (22 particles with translation, rotation & scaling)
- Dramatic collision effects (shockwave + sparks) using **all three required algorithms**
- Dynamic HUD (score, lives as hearts, level, high score)
- Four complete game states: Start Screen, Play, Pause, Game Over
- Beautiful background with gradient sky, moving clouds, and side trees

---

## 👥 Team Contributions

The project is divided into **5 equal modules**:

- **Member 1** – Background (Sky, road, DDA lane markings, clouds, trees)
- **Member 2** – Player Car (Car body, Midpoint Circle wheels, movement & tilt)
- **Member 3** – Enemy Cars (Drawing, Bresenham outlines, movement & respawn)
- **Member 4** – HUD & UI (Score, lives, level, all screens)
- **Member 5** – Game Logic (Collision, explosion, **ALL 3 algorithms in collision FX**, AABB collision detection, game states)

---

## Graphics Algorithms Used

| Algorithm                    | Primary Use                          | Additional Use                          | Primary Member |
|-----------------------------|--------------------------------------|-----------------------------------------|----------------|
| **DDA Line**                | Road markings                        | Impact rays                             | Member 1,5     |
| **Midpoint Circle**         | Player car wheels                    | Shockwave ring                          | Member 2,5     |
| **Bresenham Line**          | Enemy car outlines                   | Spark streaks                           | Member 3,5     |
| **AABB Collision Detection**| —                                    | Player vs Enemy collision               | Member 5       |

**Note**: Member 5 integrated **all three graphics algorithms (DDA, Midpoint Circle, Bresenham)** again inside the collision and explosion effects, plus implemented **AABB** for accurate real-time collision detection.

**2D Transformations Used**: Translation, Rotation, Scaling (applied throughout the game).

---

## 🎯 Controls

| Key                  | Action                          |
|----------------------|---------------------------------|
| **← Arrow / A**      | Move Left                       |
| **→ Arrow / D**      | Move Right                      |
| **SPACE**            | Start / Pause / Resume          |
| **R**                | Restart (from Game Over)        |
| **ESC**              | Quit Game                       |

---

## 🛠️ How to Build & Run

### Using Code::Blocks (Recommended)

1. Open the project file: **`Forza Horizon-99.cbp`**
2. Build → Build and Run (or press **F9**)

### Manual Compile (MinGW)

```bash
g++ main.cpp -o ForzaHorizon99 -lfreeglut -lopengl32 -lglu32 -lgdi32 -lwinmm

ForzaHorizon99.exe

Forza Horizon-99/
├── main.cpp                    
├── Forza Horizon-99.cbp        
├── bin/
│   └── Debug/                 
├── obj/
│   └── Debug/                  
└── README.md                 
