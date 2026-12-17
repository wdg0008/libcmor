# libcmor

If you've ever wanted to do more with standard, portable C 17 code, this is the library for you.
It is my personal utility library designed to provide some useful functions and structures.

## Description

Originally inspired by parts of the [.NET API](https://learn.microsoft.com/en-us/dotnet/api/system.bitconverter), this project also contains heavily templated math functions.
The heavily templated code provides [_Generic](https://en.cppreference.com/c/language/generic) selection and has a type list from `metamacros.h` (like C++ type traits).

## Building

This project uses CMake for all of the build configuration. I personally used the [CMake Tools VS Code Extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) to make the process a whole lot nicer. This will build both a static and shared[^1] library suitable to your current platform and compiler.

libcmor has been compiled successfully with the following toolchains:

- macOS 15 Apple clang
- Windows 11 26H2 VS 2026 Professional
- Debian 12 GCC 14
- Ubuntu 26.04 GCC 16

## Usage

Simply drop the headers you need in your project, link against the library, and you will be off to the races.

## Roadmap

There are several broad categories of functionality I would like to add in the future. Here's what I've thought of so far.

- [ ] Algorithms
  - [ ] Not recursive
  - [x] QuickSort
  - [x] MergeSort
  - [ ] Timsort
  - [ ] Heapsort
  - [ ] Bucket Sort
  - [ ] Radix Sort
  - [ ] Counting Sort
- [x] BitConverter
  - [x] To Type
  - [x] From type
  - [x] Reverse Bytes
  - [x] Join
  - [x] Split
- [ ] Build Improvements
  - [ ] Update CMakePresets.json to include well-known kits
  - [ ] Specify pedantic warning errors
  - [ ] Enable Link-Time Optimization
  - [ ] Separate library builds
  - [x] Generate both static and dynamic libraries
  - [x] Preserve temporary build artifacts (check macro expansions)
- [ ] Data Structures
  - [x] Stack
  - [x] Queue
  - [ ] Singly-Linked List
  - [ ] Doubly-Linked List
  - [ ] Hash Table
  - [ ] Binary Search Tree
  - [ ] B-Tree
  - [ ] Red-Black Tree
  - [ ] AVL tree
  - [ ] Dictionary
  - [ ] Ring Buffer
  - [ ] Record List
  - [x] Memory Pool
- [ ] Filters
  - [ ] Multiple types:
    - [ ] Butterworth
    - [ ] Chebyshev
    - [ ] Inverse Chebyshev
    - [ ] Elliptic
  - [ ] Order estimation
  - [ ] Normalization
  - [ ] Coefficient calculation
- [ ] Maths
  - [x] GCD
  - [ ] Euclidean reverse solver
  - [x] Quadratic solver
  - [x] Quaternions
  - [ ] Statistics
    - [x] Mean (arithmetic)
    - [ ] Mean (geometric)
    - [ ] Median
    - [ ] Mode
    - [x] Standard Deviation
  - [x] Sized division functions
  - [ ] CORDIC
  - [x] Taylor Series approximations
    - [x] Exponential and natural log
    - [x] Trig & Inverse
    - [x] Hyperbolic Trig & Inverse[^2]
  - [ ] FFT
  - [x] Convolution
- [ ] Radar
  - [x] Albersheim's equation
  - [ ] Range equation

[^1]: Can be disabled by passing `cmake . -DCMOR_BUILD_SHARED=OFF`
[^2]: Not including `acosh` because that one is a royal pain