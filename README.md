# Smart Campus Navigation and Facility Analytics

## Purpose

A C++ command-line application for facility lookup, campus graph navigation,
and academic department management. All campus records are loaded from text
files; the sample records and resulting totals are not hard-coded.

## Build and run

Requires a C++17 compiler.

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o build/smart-campus
./build/smart-campus
```

By default the program loads `data/buildings.txt`,
`data/connections.txt`, `data/facilities.txt`, and
`data/departments.txt`, in that order. To load another directory, pass it as
the first argument:

```sh
./build/smart-campus testdata/collision
```

Enter `0` to exit. The menu exposes all Milestone 1 and Final operations.
Names are matched without regard to capitalization and with surrounding
whitespace trimmed; internal spaces remain significant.

## Modules

- `src/HashTable.cpp`: facility loading, ID hash table and facility searches.
- `src/CampusGraph.cpp`: building and connection loading, graph operations,
  BFS, shortest paths, and connectivity reporting.
- `src/DepartmentTree.cpp`: department loading, tree operations, traversals,
  statistics, and node cleanup.
- `src/main.cpp`: initialization, input validation, and menu coordination.
- `include/`: public data structures and module interfaces.
- `data/`: instructor/sample input files.
- `testdata/`: collision, equal-length path, and disconnected graph fixtures.
- `tests/run_tests.sh`: integration checks for Milestone 1 and Final behavior.

## Data formats

- `buildings.txt`: one building name per line.
- `connections.txt`: `BuildingA|BuildingB`; edges are undirected.
- `facilities.txt`: `FacilityID|FacilityName|BuildingName|Category`.
- `departments.txt`: `DepartmentName|ParentName`; the root parent is `NONE`.

Blank lines and comment lines beginning with `#` are ignored. Fields are
trimmed, names preserve internal spaces, and malformed or duplicate records
are reported and skipped.

## Data structures

Facility IDs use a custom polynomial hash and separate chaining. The campus
graph uses an adjacency list, preserving building and neighbor insertion
order. Departments use a general tree with a vector of child pointers.
Implementation details and collision accounting are in
`design_document.txt`.

## Tests

Run the integration suite with:

```sh
bash tests/run_tests.sh
```

The test cases and latest results are recorded in `test_results.txt`.
