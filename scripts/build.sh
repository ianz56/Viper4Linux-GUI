#!/usr/bin/env bash
set -e

# Viper4Linux-GUI Build Script
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"

echo "=== Building Viper4Linux-GUI ==="
echo "Project Directory: ${PROJECT_DIR}"
echo "Build Directory:   ${BUILD_DIR}"

mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

qmake "${PROJECT_DIR}/V4L_Frontend.pro"
make -j"$(nproc)"

echo ""
echo "=== Build Successful! ==="
echo "Executable: ${BUILD_DIR}/V4L_Frontend"
