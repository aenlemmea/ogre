#!/bin/bash

# Ensure the user provided a pattern and a file
if [ "$#" -ne 2 ]; then
    echo "Usage: ./bench.sh <pattern> <file_path>"
    exit 1
fi

PATTERN=$1
TARGET_FILE=$2

if [ ! -f "$TARGET_FILE" ]; then
    echo "Error: File '$TARGET_FILE' not found."
    exit 1
fi

echo "=========================================="
echo " Target File: $TARGET_FILE"
echo " File Size:   $(du -h "$TARGET_FILE" | cut -f1)"
echo " Pattern:     '$PATTERN'"
echo "=========================================="

# We route output to /dev/null because printing thousands of lines 
# to a terminal is incredibly slow and will distort the actual regex speed.

echo -e "\n[*] Running standard grep..."
time grep "$PATTERN" "$TARGET_FILE" > /dev/null

echo -e "\n[*] Running ogre..."
time ./ogre "$PATTERN" "$TARGET_FILE" > /dev/null

echo -e "\n[*] Benchmark complete."
