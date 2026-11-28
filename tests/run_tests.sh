#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
temp_dir="$(mktemp -d)"
trap 'rm -rf "$temp_dir"' EXIT
binary="$temp_dir/smart-campus"
output="$temp_dir/output.txt"
passed=0

g++ -std=c++17 -Wall -Wextra -pedantic \
    "$root"/src/*.cpp -I"$root/include" -o "$binary"

assert_contains() {
    if ! grep -Fq "$2" "$1"; then
        echo "FAIL: expected output to contain: $2" >&2
        exit 1
    fi
}

run_app() {
    local data_dir="$1"
    local input="$2"
    printf '%s' "$input" | "$binary" "$data_dir" > "$output"
}

run_app "$root/data" $'1\n2\nf001\n7\nLibrary\n7\nObservatory\n7\nUnknown Hall\n0\n'
assert_contains "$output" "data/buildings.txt: 7 accepted, 0 rejected."
assert_contains "$output" "F001 | Main Reading Room | Library | Library"
assert_contains "$output" "Facility found:"
assert_contains "$output" "Reachable: 6 of 7 buildings"
assert_contains "$output" "Observatory (distance 0)"
assert_contains "$output" "Building not found: Unknown Hall"
passed=$((passed + 1))

run_app "$root/data" $'2\nf001\n2\nF999\n2\nbad\n0\n'
assert_contains "$output" "Facility found:"
assert_contains "$output" "Facility not found: F999"
assert_contains "$output" "Invalid ID. Use F followed by 3 digits."
passed=$((passed + 1))

run_app "$root/data" $'8\nLibrary\nGym\n8\nLibrary\nLibrary\n8\nUnknown Hall\nLibrary\n8\nLibrary\nUnknown Hall\n8\nUnknown Start\nUnknown Destination\n0\n'
assert_contains "$output" $'Shortest path:\nLibrary\nStudent Union\nGym\nConnections: 2'
assert_contains "$output" $'Shortest path:\nLibrary\nConnections: 0'
assert_contains "$output" "Starting building not found: Unknown Hall"
assert_contains "$output" "Destination building not found: Unknown Hall"
assert_contains "$output" "Starting building not found: Unknown Start"
assert_contains "$output" "Destination building not found: Unknown Destination"
passed=$((passed + 1))

run_app "$root/testdata/tie-path" $'8\nLibrary\nGym\n0\n'
assert_contains "$output" $'Shortest path:\nLibrary\nStudent Union\nGym\nConnections: 2'
passed=$((passed + 1))

run_app "$root/testdata/collision" $'2\nf038\n3\nroom #2\n4\nCLASSROOM\n4\nNo Category\n16\n0\n'
assert_contains "$output" "Total collisions: 1"
assert_contains "$output" "facilities.txt line 3: Invalid or duplicate facility ID."
assert_contains "$output" "Facility found:"
assert_contains "$output" "Matches: 2"
assert_contains "$output" "No facilities found in that category."
assert_contains "$output" "Classroom: 2 (100.0%)"
passed=$((passed + 1))

run_app "$root/data" $'3\nroom 101\n4\nclassroom\n10\ncOLLEGE oF sCIENCE\n11\n12\n13\n14\n15\n16\n17\n0\n'
assert_contains "$output" "Matches: 2"
assert_contains "$output" "Matches: 3"
assert_contains "$output" "Department: College of Science"
assert_contains "$output" "Parent: University"
assert_contains "$output" "Depth: 1"
assert_contains "$output" "Postorder Traversal:"
assert_contains "$output" "Level-order Traversal:"
assert_contains "$output" "Total departments: 7"
assert_contains "$output" "Leaves: 4"
assert_contains "$output" "Height: 2"
assert_contains "$output" "Connected components: 2"
assert_contains "$output" "Isolated buildings: Observatory"
passed=$((passed + 1))

run_app "$root/data" $'10\nuniversity\n10\nmissing department\n9\nAdded Department\nmissing parent\n9\nuniversity\nUniversity\n12\n0\n'
assert_contains "$output" "Department: University"
assert_contains "$output" "Parent: None"
assert_contains "$output" "Department not found: missing department"
assert_contains "$output" "Parent department not found."
assert_contains "$output" "Department already exists."
assert_contains "$output" "Preorder Traversal:"
passed=$((passed + 1))

run_app "$root/testdata/disconnected" $'7\nNorth Hall\n7\nIsolated Hall\n7\nUnknown Hall\n8\nNorth Hall\nIsolated Hall\n15\n16\n17\n0\n'
assert_contains "$output" "Reachable: 3 of 4 buildings"
assert_contains "$output" "Reachable: 1 of 4 buildings"
assert_contains "$output" "Building not found: Unknown Hall"
assert_contains "$output" "No path exists between North Hall and Isolated Hall."
assert_contains "$output" "No departments available."
assert_contains "$output" "Height: N/A"
assert_contains "$output" "No facilities available."
assert_contains "$output" "Connected components: 2"
passed=$((passed + 1))

run_app "$root/testdata/disconnected" $'9\nRoot Department\n10\nroot department\n15\n0\n'
assert_contains "$output" "Enter department name:"
if grep -Fq "Enter parent department:" "$output"; then
    echo "FAIL: adding the first department prompted for a parent" >&2
    exit 1
fi
assert_contains "$output" "Department: Root Department"
assert_contains "$output" "Parent: None"
assert_contains "$output" "Height: 0"
passed=$((passed + 1))

run_app "$root/data" $'\nnot a number\n99\n0\n'
assert_contains "$output" "Invalid choice. Enter a menu number from 0 to 17."
assert_contains "$output" "Goodbye!"
passed=$((passed + 1))

run_app "$root/data" $'3\n\n4\n \t \n7\n \t \n9\n\n0\n'
assert_contains "$output" "Facility name cannot be blank."
assert_contains "$output" "Category cannot be blank."
assert_contains "$output" "Building name cannot be blank."
assert_contains "$output" "Department name cannot be blank."
passed=$((passed + 1))

edge_dir="$temp_dir/edge-cases"
mkdir -p "$edge_dir"
printf ' # comment\r\n Library \r\nlibrary\r\nScience Building\r\nInvalid|Name\r\n' > "$edge_dir/buildings.txt"
printf ' Library | Science Building \r\nScience Building|Library\r\nLibrary|Library\r\nMissing|Library\r\nLibrary|Science Building|Extra\r\n' > "$edge_dir/connections.txt"
printf 'F000|Room #1|Library|Classroom\r\nf038|Room #1|library|classroom\r\nf000|Duplicate|Library|Classroom\r\nF001|Bad|Missing|Classroom\r\nF002|Missing category|Library|\r\nF003|Extra|Library|Category|extra\r\nF004|Too few|Library\r\n' > "$edge_dir/facilities.txt"
printf 'Root|none\r\nChild|root\r\nchild|Root\r\nOrphan|Nobody\r\nBad|Root|Extra\r\n' > "$edge_dir/departments.txt"
run_app "$edge_dir" $'0\n'
assert_contains "$output" "buildings.txt line 3: Duplicate building library"
assert_contains "$output" "buildings.txt line 5: Invalid building name; field separator is not allowed."
assert_contains "$output" "connections.txt line 2: Duplicate connection."
assert_contains "$output" "connections.txt line 3: Self-connection."
assert_contains "$output" "connections.txt line 4: Unknown building."
assert_contains "$output" "facilities.txt line 3: Invalid or duplicate facility ID."
assert_contains "$output" "facilities.txt line 4: Unknown building Missing"
assert_contains "$output" "facilities.txt line 5: Missing information."
assert_contains "$output" "facilities.txt line 6: Invalid field count."
assert_contains "$output" "facilities.txt line 7: Invalid field count."
assert_contains "$output" "Total collisions: 1"
assert_contains "$output" "departments.txt line 3: Duplicate department or unknown parent."
assert_contains "$output" "departments.txt line 4: Duplicate department or unknown parent."
passed=$((passed + 1))

empty_dir="$temp_dir/empty"
missing_dir="$temp_dir/missing"
mkdir -p "$empty_dir" "$missing_dir"
for filename in buildings connections facilities departments; do
    : > "$empty_dir/$filename.txt"
done
run_app "$empty_dir" $'5\n6\n7\nUnknown\n15\n16\n17\n0\n'
assert_contains "$output" "No buildings available."
assert_contains "$output" "Total facilities: 0"
assert_contains "$output" "Height: N/A"
assert_contains "$output" "Connected components: 0"
run_app "$missing_dir" $'0\n'
assert_contains "$output" "Cannot open file:"
assert_contains "$output" "facilities.txt: 0 accepted, 0 rejected."
passed=$((passed + 1))

echo "PASS: $passed integration test groups"
