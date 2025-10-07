# DDDVisulizer

A desktop viewer for Wavefront OBJ models, built with C++17 and OpenGL 3.3. It renders mesh edges in amber and vertices in white. You can fly the camera around the model with the keyboard.

![Wireframe torus with amber edges and white vertices on a dark background](docs/wireframe.png)

## Build and run on Ubuntu

Install the compiler, CMake, and OpenGL development libraries:

```bash
sudo apt install build-essential cmake git libgl-dev libglx-dev libopengl-dev \
  libglew-dev libglfw3-dev libglm-dev
```

Clone the repository, build it, and open the sample torus:

```bash
git clone https://github.com/saveliyb/DDDVisulizer.git
cd DDDVisulizer
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build
./app ../examples/torus.obj
```

Run the app from `build/`, where CMake copies the shaders. To open another model, pass its path as the first argument, for example `./app /path/to/model.obj`.

## Controls

| Keys | Action |
| --- | --- |
| `W` / `S` | Move forward / backward |
| `A` / `D` | Move left / right |
| `Q` / `E` | Move down / up |
| Arrow keys | Turn the camera |

The OBJ loader reads vertex positions and faces with positive vertex indices. The viewer displays geometry without applying materials or textures.
