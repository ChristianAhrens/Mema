---
name: unit-tests
description: Writing, running or fixing unit tests.
---

# Unit tests

- Suites: `Tests/` (MemaTests), `MemaMo/Tests/`, `MemaRe/Tests/`, based on `juce::UnitTest`.
- The test `.jucer` files only export a Linux Makefile. On macOS use CMake for MemaTests:

      cmake -S Tests -B build/tests -DCMAKE_BUILD_TYPE=Release && cmake --build build/tests -j8
      build/tests/MemaTests_artefacts/Release/MemaTests

- A new test file or tested source goes into the test `.jucer` **and**, for MemaTests, `Tests/CMakeLists.txt`.
- `ThemeGoldenValuesTest` pins theme values: dump them from the running code, never type them.

- A test that fails because the product is wrong stays correct: do not bend it to pass. Name the bug, and fix it in a separate commit with a regression test when asked.
- Split test files by the unit under test, not by the order they were written.
- Same copyright header as other sources.
