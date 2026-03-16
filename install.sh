#!/bin/bash

# Configuration
SOURCE_FILE="gclone.c"
BINARY_NAME="gclone"
INSTALL_PATH="/usr/local/bin"

echo "--- GClone Installer ---"

# Check if source file exists
if [ ! -f "$SOURCE_FILE" ]; then
    echo "Error: $SOURCE_FILE not found in current directory."
    exit 1
fi

# Check for gcc
if ! command -v gcc &> /dev/null; then
    echo "Error: gcc is not installed. Install it with: sudo apt install gcc"
    exit 1
fi

# Compilation
echo "Compiling $SOURCE_FILE..."
gcc "$SOURCE_FILE" -o "$BINARY_NAME"

if [ $? -ne 0 ]; then
    echo "Error: Compilation failed."
    exit 1
fi

# Installation
echo "Installing $BINARY_NAME to $INSTALL_PATH..."
sudo mv "$BINARY_NAME" "$INSTALL_PATH/"
sudo chmod +x "$INSTALL_PATH/$BINARY_NAME"

if [ $? -eq 0 ]; then
    echo "--- Installation Successful ---"
    echo "You can now use '$BINARY_NAME' from anywhere."
else
    echo "Error: Failed to move binary. Do you have sudo privileges?"
    exit 1
fi