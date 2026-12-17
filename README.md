# Physics Sandbox

## Video Demo of the Engine

[Screencast from 2026-06-09 21-35-17.webm](https://github.com/user-attachments/assets/9dd5d877-ce12-40a9-9aef-d7ae04e8648d)

A custom 2D particle simulation and physics engine built from scratch in C++23.

## Dependencies

This project requires a compiler that supports **C++23**, along with **CMake** and **SDL2** for windowing and rendering.

If you are on a Debian/Ubuntu-based Linux distribution, you can install all necessary build tools and libraries via `apt`:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libsdl2-dev
```

## Build Instructions

This project is configured for an out-of-source CMake build. Run the following commands from the root directory of the project to configure and compile:

```bash
# 1. Generate the build system inside a new 'build' folder
cmake -B build

# 2. Compile the project
cmake --build build
```

## Running the Simulation

After a successful compilation, the executable will be located inside your `build` directory. You can run it directly from the root folder:

```bash
./build/physics_sandbox
```

### Simulation flags

You can pass the following flags to the executable to customize the simulation:

`--ticks` or `-t`: Number of simulation ticks to run before exiting. This can be used for benchmarking, if you don't give this argument the simulation will run indefinitely. You can also specify how many ticks you want to run by giving an integer value after the flag. For example, `--ticks 1` will run the simulation for one million ticks. This mode also runs as many ticks per second on the simlation as possible.

`--tick-rate` or `-tr`: The number of ticks to run per second in the physics simulation. This can be used to slow down or speed up the simulation. The default value is 144 ticks per second. Example usage `--tick-rate 60` will run the simulation at 60 ticks per second.
