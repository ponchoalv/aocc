# AOC C Build System (nob)

This project uses a custom build system called `nob` (short for "No Build") that provides convenient commands for managing Advent of Code solutions in C.

## Setup

Clone with `git clone --recurse-submodules https://github.com/ponchoalv/aocc.git`, or initialize the `clibs` dependency in an existing checkout:

```bash
git submodule update --init --recursive
```

Bootstrap the build system once:
```bash
cc -o nob nob.c
```

After that, `nob` will automatically rebuild itself when `nob.c` is modified.

## Commands

### Default Behavior
```bash
./nob
```
Builds and runs 2018 day 6 (the default).

### Create New Day Template
```bash
./nob new-day <year> <day>
```

Creates a new day template with organized folder structure:
- Day directory: `src/<year>/day<DD>/`
- Source file: `src/<year>/day<DD>/solution.c`
- Input file: `src/<year>/day<DD>/input.txt`
- Example file: `src/<year>/day<DD>/example.txt`
- README file: `src/<year>/day<DD>/README.md`

**Example:**
```bash
./nob new-day 2024 1
```

This creates the directory `src/2024/day01/` with:
- `solution.c` - C89 compatible template with boilerplate code
- `input.txt` - Empty input file for your puzzle input
- `example.txt` - Empty example file for test cases
- `README.md` - Template for problem description and notes

### Build and Run Solution
```bash
./nob solve <year> <day> [input_file]
```

Builds and runs a specific day's solution. If no input file is specified, it automatically uses the `input.txt` file in the day's directory.

**Examples:**
```bash
./nob solve 2024 1                              # Uses src/2024/day01/input.txt
./nob solve 2024 1 src/2024/day01/example.txt   # Uses example file
./nob solve 2024 1 custom_input.txt             # Uses custom input file
./nob solve 2018 7                              # Builds and runs 2018 day 7
```

### Help
```bash
./nob --help
```

Shows usage information.

## Folder Structure

The new organized structure provides better separation and organization:

```
aocc/
├── nob.c              # Build system source
├── nob.h              # Build system library  
├── nob                # Build system executable
├── libs/              # Helper libraries and compatibility headers
│   └── clibs/         # Git submodule providing pch_ds.h and pch_arena.h
├── src/               # Source code
│   ├── template.c     # Template for new days
│   ├── 2018/          # Year-specific solutions
│   │   ├── day01/     # Individual day folders
│   │   │   ├── solution.c
│   │   │   ├── input.txt
│   │   │   ├── example.txt
│   │   │   └── README.md
│   │   └── day02/
│   ├── 2023/
│   └── 2024/
│       ├── day01/
│       ├── day02/
│       └── day03/
└── build/             # Compiled executables
    ├── 2018/
    ├── 2023/
    └── 2024/
```

## Template Structure

The generated template (`src/template.c`) is C89 compatible and includes:

- **Headers**: Standard C libraries + AOC helper library
- **Data Structures**: Placeholder struct for problem-specific data
- **Functions**: 
  - `solve_part1(FILE* file)` - Part 1 implementation
  - `solve_part2(FILE* file)` - Part 2 implementation
  - `print_solution()` - Formatted output
- **Main Function**: File handling, timing, and coordination
- **Arena Allocator**: Memory management using the arena pattern
- **Examples**: Common parsing patterns in comments

## Key Features

1. **Organized Structure**: Each day has its own folder with all related files
2. **C89 Compatibility**: All generated code (except `nob.c` and `nob.h`) maintains C89 compatibility
3. **Auto-rebuild**: `nob` rebuilds itself when modified
4. **Arena Allocator**: Efficient memory management with automatic cleanup
5. **Timing**: Built-in performance measurement
6. **Flexible Input**: Can specify custom input files or use default `input.txt`
7. **GSL Support**: Automatic GSL library linking for specific days (e.g., 2023 day 24)
8. **Self-contained**: Each day folder contains all necessary files

## Compiler Flags

The build system uses these flags:
- `-std=gnu89` - C89 with GNU extensions
- `-O3` - Optimization level 3
- `-Wall -Wextra` - Extended warnings
- `-I./libs/` - Include path for helper libraries

Special handling for GSL (GNU Scientific Library) on specific days that require mathematical functions.

## Examples

### Creating and Running a New Solution

1. Create template:
   ```bash
   ./nob new-day 2024 2
   ```

2. Edit `src/2024/day02/solution.c` and implement your solution

3. Add your puzzle input to `src/2024/day02/input.txt`

4. Add test cases to `src/2024/day02/example.txt`

5. Build and run:
   ```bash
   ./nob solve 2024 2
   ```

### Working with Different Input Files

```bash
# Use default input.txt
./nob solve 2024 2

# Use example input for testing
./nob solve 2024 2 src/2024/day02/example.txt

# Use custom input
./nob solve 2024 2 my_custom_input.txt
```

### Workflow Example

```bash
# Create new day
./nob new-day 2024 5

# Test with example data first
echo "example data" > src/2024/day05/example.txt
./nob solve 2024 5 src/2024/day05/example.txt

# Add real input and run
./nob solve 2024 5
```

## Benefits of Folder Structure

1. **Organization**: Each day is self-contained with all related files
2. **Multiple Inputs**: Easy to manage different input files (main, example, custom)
3. **Documentation**: Each day can have its own README with problem description
4. **Version Control**: Clear separation of different days' work
5. **Scalability**: Easy to navigate and manage as the number of solutions grows

## Notes

- The system automatically creates year directories as needed
- Day folders use zero-padded format (day01, day02, etc.) for better sorting
- Build artifacts are organized by year in the `build/` directory
- All memory management uses arena allocation for automatic cleanup
- The template includes common parsing patterns and examples in comments
- Input files are automatically detected and used when available