#!/bin/bash

CORPUS="data"
TARGET="the"
OUTPUT="benchmark_results.txt"

echo "Running benchmarks..." > $OUTPUT
echo "Corpus: $CORPUS" >> $OUTPUT
echo "Target: $TARGET" >> $OUTPUT
echo "--------------------------------" >> $OUTPUT

# Sequential
echo "Running Sequential..."
./bin/text_analytics $CORPUS $TARGET 1 seq >> $OUTPUT
echo "--------------------------------" >> $OUTPUT

# File-level Parallelism
for t in 1 2 4 8; do
    echo "Running File-level Parallelism with $t threads..."
    ./bin/text_analytics $CORPUS $TARGET $t file >> $OUTPUT
done
echo "--------------------------------" >> $OUTPUT

# Intra-file Parallelism
for t in 1 2 4 8; do
    echo "Running Intra-file Parallelism with $t threads..."
    ./bin/text_analytics $CORPUS $TARGET $t intra >> $OUTPUT
done
echo "--------------------------------" >> $OUTPUT

echo "Done. Results saved to $OUTPUT"
