# robotics-cp

C / C++ robotics algorithm implementations and verification workspace, structured with a ROS 2-style `.repos` manifest (`vcstool`) for external reference repositories.

## Directory Layout

```text
robotics-cp/
├── reference.repos          # External reference repo manifest (vcstool compatible)
├── reference/               # Ignored by git; populated via `vcs import`
│   └── PythonRobotics/      # Read-only reference (AtsushiSakai/PythonRobotics)
├── CMakeLists.txt           # Root CMake (C11 / C++20 + Eigen3 + CTest)
├── include/pr_cpp/          # Shared C++ utilities
├── tests/                   # Shared utility tests
├── lessons/                 # Per-topic C / C++ implementations
│   └── 01_state_machine/
│       ├── CMakeLists.txt
│       ├── c/{include,src,tests}/
│       └── cpp/{include,src,tests}/
├── verify/                  # Numerical comparison scripts (Python vs C/C++)
└── pyproject.toml / uv.lock # Python environment for reference & verification
```

## Setup

### 1. Import reference repositories (ROS 2 `vcstool` style)

```bash
mkdir -p reference
vcs import reference < reference.repos
```

*(If `vcstool` is not installed, `git clone https://github.com/AtsushiSakai/PythonRobotics.git reference/PythonRobotics` creates the same layout.)*

### 2. Build and test C / C++

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

### 3. Sync Python environment for reference / verification (`uv`)

```bash
uv sync --locked
uv run --locked pytest reference/PythonRobotics/tests/test_extended_kalman_filter.py
```
