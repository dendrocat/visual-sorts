# Visual Sorts

Real-time visualization of sorting algorithms in C++23 and SFML 3.

The program shuffles an array, then sorts it sequentially using all connected algorithms
and displays every swap, comparison, and element write. Next to the visualization,
it shows statistics: the name of the current algorithm, array size, and the number of
comparisons, writes, and swaps.

> **Project idea:** the implementation is inspired by
> [66-m/sorting-visualizer](https://github.com/66-m/sorting-visualizer) —
> _See and hear Sorting Algorithms in Real Time: 22 Algorithms, 30 Visuals_.
> This is not a fork, but an independent implementation in C++/SFML that reproduces the
> core idea: clearly demonstrating how sorting algorithms work. Unlike the original,
> this project does not yet include audio and uses its own set of visualizations.

## Features

- Real-time visualization of sorting.
- Two display modes: bars (`Bar`) and an ellipse (`Ellipse`).
- Automatic array shuffling before each algorithm.
- Sequential execution of all registered algorithms.
- Counting of comparisons, writes, and swaps.
- Synchronization between the sorting thread and the rendering thread: a specified number
  of operations is performed per frame, so the algorithm does not finish instantly.
- Gradient coloring of elements: from blue through yellow to red.

## Implemented algorithms

- **Shuffler** — Fisher–Yates shuffling before each sorting run.
- **BubbleSort**
- **SelectionSort**
- **MergeSort**
- **QuickSort (Lomuto partition scheme)**
- **QuickSort (Hoare partition scheme)**
- **QuickSort with a random pivot**
- **QuickSort with two pivots**
- **RadixSort with base 2, 10, 16, 256**
- **CountSort**

To add an algorithm, add the corresponding call
`_registry.push_back(ENTRY_CREATOR(MySort))` to `src/sorts/AlgorithmFactory.cpp`.

## Visualizations

- **`Bar`** — classic bars, where the height corresponds to the value.
- **`Ellipse`** — points on an ellipse: the angle depends on the element's position in
  the array, while the distance from the center depends on how much the current value
  differs from its original value.

The active visualization is selected using the `-t`/`--type` command-line argument:

```bash
./build/debug/main -t Bar
```

## Requirements

- Linux (the font path in `src/main.cpp` is configured for Linux).
- A compiler with C++23 support.
- CMake 3.22 or newer.
- SFML 3 (the `Graphics` component).
- Ninja (used by CMake).

For example, on Arch Linux:

```bash
sudo pacman -S cmake ninja sfml
```

## Build and run

Alternatively, build directly with CMake:

```bash
cmake --preset debug
cmake --build --preset debug --target main

./build/debug/main
```

## Tests

Program can be tested with different cmake presets:

- `debug`
- `tsan` (thread sanitizing)
- `asan` (address and UB sanitizing)

Example for `debug` preset:

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

## Configuration

The main parameters are set through CLI arguments:

| Argument         | Meaning                                         |
| ---------------- | ----------------------------------------------- |
| `-h, --help`     | Show help                                       |
| `-l, --list`     | Show available visualization types              |
| `-t, --type`     | Set visualization type (default: `bar`)         |
| `-s, --size`     | Set array size [10, 50000] (default: 1000)      |
| `-g, --gate`     | Set operations per frame [1, 1000] (default: 5) |
| `--no-linear`    | Disable linear sorts                            |
| `--no-nlogn `    | Disable logarithm sorts                         |
| `--no-quadratic` | Disable quadratic sorts                         |

## Architecture

```
src/
├── main.cpp                    # entry point
├── include/
│ ├── macroses.hpp              # project-wide macros
│ ├── Random.hpp                # wrapper around std::mt19937
│ ├── Complexity.hpp            # enum flags with all available sorting complexities
│ └── VisualType.hpp            # enum with all available visualization types
├── exceptions/
│ ├── SortCanceledException.hpp # thrown when the sorting thread is stopped
│ └── FontNotFoundException.hpp # thrown when the embedded font cannot be loaded
├── args/
│ ├── include/args/
│ │ ├── Args.hpp                # public facade over parser and validator
│ │ ├── Options.hpp             # parsed CLI options
│ │ └── Usage.hpp               # public API for --help and --list
│ ├── OptionSpec.hpp            # option table, defaults and constraints
│ ├── VisualNames.hpp           # VisualType <-> name helpers
│ ├── ArgsErrors.hpp            # internal parse/validation exceptions
│ ├── ArgsParser                # CLI argument parser
│ ├── ArgsValidator             # validator for numeric values
│ └── Usage                     # implementation of --help and --list
├── model/
│ ├── ImmutableModel            # read-only interface used by the visualizer
│ ├── MutableModel              # mutating interface used by sorting algorithms
│ ├── VectorModel               # array, markers for modified elements, counters
│ ├── SyncGate                  # synchronization between the sorting and rendering threads
│ └── SyncingModel              # facade over VectorModel and SyncGate; Locked holds the lock
├── sorts/
│ ├── SortingAlgorithm.hpp      # algorithm interface
│ ├── AlgorithmFactory          # algorithm factory
│ ├── Shuffler                  # Fisher–Yates shuffling
│ └── *Sort.hpp                 # algorithm implementations
├── visual/
│ ├── VisualizerFactory         # visualization registry
│ ├── VectorVisualizer          # base visualization class
│ ├── Bar                       # bar visualization
│ ├── Ellipse                   # points-on-ellipse visualization
│ └── Statistics.hpp            # textual visualization statistics
└── app/
├── App                         # window, scene and sorting manager creation
├── SortingManager              # thread, shuffling, and algorithm execution
└── Scene                       # scene displayed while the application is running
tests/
├── test_args.cpp               # test parsing and validating arguments
├── test_usage.cpp              # test usage of program
├── test_model.cpp              # test wrapper of vector
├── test_sync.cpp               # test multithreading
├── test_factory.cpp            # test algorithm factory
├── test_sorts.cpp              # test every sort in algorithm factory
├── test_visual.cpp             # test visualizers and their factory
└── test_app.cpp                # test App, Scene and SortingManager
```

### How it works

1. `VectorModel` stores an array of values `0..N-1`, flags for modified elements, and counters for comparisons, writes, and swaps.
2. `SyncingModel` intercepts the `compare`, `set`, and `swap` operations. Before each operation, it calls `SyncGate::check()`.
3. `SyncGate` allows `gateSteps` operations to pass, then blocks the sorting thread until the next frame. `App::step()` obtains a `SyncingModel::Locked` view, which holds the model lock while `Scene::update()` reads the scene through the `ImmutableModel` interface. The lock is released at the end of the frame, thereby controlling the visualization speed. Since `SyncingModel` only exposes the `MutableModel` interface, the locked view is the only `ImmutableModel` that can be obtained from it.
4. `SortingManager` launches a `std::jthread`. Inside it, the array is shuffled, then all algorithms from `AlgorithmFactory` are executed sequentially with a 2-second pause between stages.
5. The visualizer reads only marked (`markered`) elements in `update()` and updates their positions; `clearMarkers()` resets the flags after each frame.
6. The sorting thread can be stopped via `std::stop_token`: `SyncGate` throws `SortCanceledException`, which is caught in `SortingManager`.

## Adding your own algorithm

1. Create a header file in `src/sorts/`, for example `MySort.hpp`.
2. Inherit from `SortingAlgorithm` and implement the `name()` and `sort()` methods. In `sort()`, use only `SyncingModel` operations: `get`, `compare`, `set`, and `swap`, so that both visualization and statistics work correctly.

```cpp
#pragma once

#include "sorts/SortingAlgorithm.hpp"

class MySort final : public SortingAlgorithm {
  public:
    [[nodiscard]] const AlgorithmInfo& info() const noexcept override {
        static AlgorithmInfo info{ .name = "MySort",
           .complexity = Complexity::MySortComplexity };
        return info;
    }

    void sort(VectorModel& model) override {
        // ...
    }
};
```

3. Include the header and register the algorithm in `src/sorts/AlgorithmFactory.cpp`:

```cpp
#include "sorts/MySort.hpp"

void AlgorithmFactory::init() {
_registry.push_back(ENTRY_CREATOR(MySort));
}
```

## Adding your own visualization

1. Inherit from `VectorVisualizer`.
2. Implement `onSetSize()`, `onDraw()`, and `update()`.
3. Add the new visualization type to `src/include/VisualType.hpp`:

```cpp
#define VISUAL_TYPES(X) \
    X(Bar)              \
    X(Ellipse)          \
    X(MyVisual)
```

4. Register the visualization in `src/visual/VisualizerFactory.cpp`:

```cpp
void VisualizerFactory::init() {
addVisual(visual::VisualType::MyVisual,
  [](const VectorModel& model) { return std::make_unique<MyVisual>(model); });
}
```

## Acknowledgments

- [66-m/sorting-visualizer](https://github.com/66-m/sorting-visualizer) - the original project idea and source of inspiration.
- [SFML](https://www.sfml-dev.org/) - windowing and graphics.
- [JetBrains Mono](https://www.jetbrains.com/lp/mono/) - the font embedded in the application, licensed under [OFL.md](OFL.md).
