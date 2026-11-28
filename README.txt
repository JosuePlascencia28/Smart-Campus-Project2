Smart Campus Navigation and Facility Analytics

Purpose
-------
This C++17 command-line program loads campus buildings, walkway connections,
facilities, and departments from text files. It provides facility lookup,
graph navigation and reporting, and department-tree operations.

Build and run
-------------
From the project root:

  mkdir -p build
  g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o build/smart-campus
  ./build/smart-campus

The default data folder is data/. To use another folder, pass it as the first
argument, for example:

  ./build/smart-campus testdata/collision

Enter 0 at the menu to exit.

Directory layout
----------------
src/       C++ implementations and menu
include/   Header files
data/      Sample input files
testdata/  Graph and collision test fixtures
tests/     Integration test runner

See README.md for module details and design_document.txt for data-structure
choices. Run the tests with: bash tests/run_tests.sh
