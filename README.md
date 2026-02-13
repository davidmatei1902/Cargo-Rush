# Cargo Rush

This project implements a 3D top-down simulation game developed in C++ using OpenGL. It simulates a high-pressure cargo delivery network where player must manage train routes, collect geometric resources, and fulfill orders against a ticking clock.

The application demonstrates core computer graphics concepts including 3D object composition from primitives, AABB-style collision logic, custom shader-based visual feedback, and linear interpolation for movement animation.

![General Overview](/media/overview.png)
<p align = "center"> 
<em> Game Overview </em>
</p>


## Key Features
### 1. Strategic Traffic Control
Unlike traditional driving games, the player acts as the **"switchman."** The train moves automatically along the track system. The player's role is to guide the train through complex intersections (3-way or 4-way junctions) by selecting **the correct direction**. This requires quick reflexes and spatial awareness to navigate bridges, tunnels, and ground tracks efficiently, since **each kind of track has its own maximum speed the train can pass by**.

![Gameplay Demo](media/gameplay.gif)

<p align = "center"> 
<em> Gameplay Loop </em>
</p>

### 2. The Cargo & Delivery Loop
The gameplay revolves around a centralized logistics hub and a procedurally generated order system:
* **Orders:** The Central Station generates a randomized list of 5 geometric resources (Spheres, Cubes, Pyramids).

![Order Randomisation](/media/order_randomisation.gif)

* **Collection:** The player must navigate to specific satellite stations to pick up the required items.
* **Delivery:** Once the cargo list is complete, the train must return to the hub to complete the delivery and reset the timer.

<p align="center">
  <img src="media/order_finish_circle.png" alt="General Overview">
</p>

### 3. Visual Urgency (Time Mechanic)
Time management is critical. The game creates visual tension not just through a UI timer, but through the environment itself. A custom **Fragment Shader** modifies the appearance of the **Central Station** based on the remaining time. As the timer approaches zero, the station interpolates from its original blue color to an intense red, signaling an impending Game Over.

![Shader Effect](/media/gameplay_shader_changing.gif)

<p align = "center"> 
<em> Shader changing color as time passes. (Time Speed increased 5x for demonstration) </em>
</p>

### 4. Constructed 3D Environment
The map is constructed entirely from code using geometric primitives. No external models were imported; every object—from the locomotive engine to the mountain range and river system—is built by transforming and assembling basic shapes (cubes, cylinders, spheres). The environment features:
* **Terrain:** Multiple elevation levels including water bodies (rivers, lakes) and mountains.

<p align="center">
  <img src="media/overview_lake.png" width="45%" />
  &nbsp;&nbsp;&nbsp;&nbsp;
  <img src="media/overview_central_mountain.png" width="45%" />
  <br>
  <em>Lake + Central Mountain</em>
</p>

<p align="center">
  <img src="media/overview_west_river.png" width="20%" />
  &nbsp;&nbsp;&nbsp;&nbsp;
  <img src="media/overview_east_river.png" width="17%" />
  <br>
  <em>West + East River</em>
</p>

* **Infrastructure:** Distinct visual styles for ground rails - which are **white**, suspended bridges - which are **grey**, and tunnels - which are **brown**.

---

## End Game & Scoring System

When the timer runs out, the game transitions to a detailed "Game Over" screen rendered via a 2D overlay. The system evaluates the player's efficiency based on several metrics:

* **Orders Completed:** How many full deliveries were made.
* **Shapes Collected:** Total individual items picked up.
* **Rails Traversed:** Distance traveled (efficiency metric).

![Game Over Screen](media/gameover_screen.png)

<p align = "center"> 
<em> Game Over Screen Overview </em>
</p>



Based on the number of completed orders, the game assigns a dynamic performance rating:
* **0-1 Orders:** "Boo!! You could've done better! :/"
* **2-3 Orders:** "Not bad! You have potential! :)"
* **4+ Orders:** "Great job! You're a pro! :D"

## How to Run

This project relies on the **EGC (Elemente de Grafică pe Calculator)** framework provided by the Faculty of Computer Science. To run the game locally, you must integrate the source files into the framework structure:

1.  **Prerequisites:** Ensure you have **Visual Studio 2022** (or a compatible version) installed.
2.  **Get the Framework:** Download the base EGC framework.
3.  **Setup Files:**
    * Navigate to the framework's directory: `src/lab_m1/`.
    * Create a new folder (e.g., `CargoRush`).
    * Copy all `.cpp`, `.h`, and `shaders` from this repository into that new folder.
4.  **Link the Project:**
    * Open `lab_list.h` in the framework.
    * Add the header inclusion: `#include "lab_m1/CargoRush/CargoDeliveryGameController.h"`.
    * Add the world instance to the main loop list.
5.  **Build:** Open the `.sln` file in Visual Studio 2022, build the solution, and run.


---

## Technical Implementation Details

### Track Navigation Logic
The train movement uses linear interpolation (`glm::lerp`) between rail nodes. At junctions, the system calculates the dot product between the player's input vector and the available rail directions. The path with the highest alignment is selected as the next route.

```cpp
// Logic for selecting the track at a junction based on input
float alignment = glm::dot(inputDir, railDir);
if (alignment > 0.6f && alignment > maxDot) {
    maxDot = alignment;
    bestRail = r;
}
```

### Dynamic Shader Feedback
The visual urgency effect is handled in the fragment shader. A uniform u_time_factor (normalized 0.0 to 1.0) drives a mixing function between the base color and the alert color.

```cpp
// Fragment Shader logic for the Central Station
if (u_is_central_station == 1) {
    vec3 target_red = vec3(1.0, 0.0, 0.0);
    // Smoothly transition color based on time remaining
    final_color = mix(frag_color, target_red, u_time_factor);
}
```

### Collision Detection
Interaction between the train and stations uses distance-based checking. When the train enters the proximity radius of a station, the game logic triggers item collection or order completion.


## User Controls

The game uses a static high-angle camera to provide a clear view of the entire rail network.

| Input | Action |
| :--- | :--- |
| **W** | Guide Train **North** |
| **S** | Guide Train **South** |
| **A** | Guide Train **West** |
| **D** | Guide Train **East** |
| **Q** | Guide Train **North-West** (Diagonal) |
| **E** | Guide Train **North-East** (Diagonal) |
| **Z** | Guide Train **South-West** (Diagonal) |
| **C** | Guide Train **South-East** (Diagonal) |
| **R** | Restart Game (After Game Over) |
| **Right Click + Mouse** | Pan/Rotate Debug Camera |