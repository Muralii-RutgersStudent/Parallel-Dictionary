# Parallel Dictionary and Text Analytics

## Overview
This project implements a parallel text analytics tool in C++ using OpenMP. It is designed to efficiently count word occurrences in large text corpora by leveraging multi-core processors. The project demonstrates two types of parallelism:
1.  **File-level Parallelism**: Distributing different files across threads.
2.  **Intra-file Parallelism**: Splitting a single large file into chunks and processing them in parallel.

## Project Structure

### `src/`
Contains the source code for the application.
-   **`main.cpp`**: The entry point of the application. It parses command-line arguments, sets up the `TextAnalytics` object, and measures execution time.
-   **`TextAnalytics.h` / `.cpp`**: The core logic class.
    -   `count_sequential`: Baseline single-threaded implementation.
    -   `count_parallel_file`: Uses OpenMP to process multiple files in parallel.
    -   `count_parallel_intra`: Uses memory mapping (simulated via buffer reading) and OpenMP to process chunks of a single file in parallel. Handles word boundary conditions to avoid splitting words across chunks.
-   **`Utils.h` / `.cpp`**: Helper functions.
    -   `get_files_in_directory`: Lists `.txt` files in a given directory.
    -   `tokenize`: Splits a string into tokens (words), handling punctuation and case conversion.

### `include/`
Header files are located in `src/` for simplicity in this project, but this folder is reserved for external headers if needed.

### `data/`
Contains the input text data.
-   **`great_expectations.txt`**: The text corpus used for benchmarking (Charles Dickens's *Great Expectations*).

### `scripts/`
Helper scripts.
-   **`benchmark.sh`**: A Bash script to automate running the application with different modes (sequential, file, intra) and thread counts (1, 2, 4, 8), saving the output to `benchmark_results.txt`.

### `bin/`
Contains the compiled executable `text_analytics` after running `make`.

### `obj/`
Intermediate object files generated during compilation.

### `Makefile`
Build configuration file.
-   **`make`**: Compiles the project and produces the `bin/text_analytics` executable.
-   **`make clean`**: Removes compiled binaries and object files.

## How to Run

### Prerequisites
-   C++ compiler with OpenMP support (GCC or Clang with libomp).
-   `make` utility.

### Build
```bash
make
```

### Run Manually
```bash
./bin/text_analytics <corpus_path> <target_word> <num_threads> <mode>
```
-   **`corpus_path`**: Path to the directory containing `.txt` files (e.g., `data`).
-   **`target_word`**: The word to search for (e.g., "the").
-   **`num_threads`**: Number of threads to use.
-   **`mode`**:
    -   `seq`: Sequential (single-threaded).
    -   `file`: File-level parallelism.
    -   `intra`: Intra-file parallelism.

**Example:**
```bash
./bin/text_analytics data "expectation" 4 intra
```

### Run Benchmarks
To run a full suite of tests and see the performance scaling:
```bash
./scripts/benchmark.sh
```
The results will be saved to `benchmark_results.txt`.
