# Two-Ball Collision

A C++ and SFML program that simulates two balls moving on a plane. During a central elastic collision, it calculates the impulse along the line between the centers and accounts for each ball's mass. The walls reflect the balls.

Controls:

- **1 / 2** - select ball A or B;
- **Up / Down** - increase / decrease the selected ball's mass;
- **W / A / S / D** - change its vertical / horizontal velocity (before collision, this changes the initial velocity);
- **Space** - pause;
- **R** - reset to the initial parameters;
- **Esc** - exit.

Mass is measured in kilograms and velocity in pixels per second. Initially, the balls move toward each other with equal masses and speeds. Press R after the collision to repeat the experiment.

## Run in Visual Studio

1. Install Visual Studio with **Desktop development with C++** and **C++ CMake tools for Windows**.
2. Open this project folder in Visual Studio (**File → Open → Folder**).
3. Wait for CMake configuration to finish. The project uses SFML through vcpkg; set `VCPKG_ROOT` to install the dependency.
4. Select the **SFML_Collision** target and run it with **F5** or **Ctrl+F5**.

The font is in `resources/fonts/arial.ttf` and is copied next to the executable during the build.
