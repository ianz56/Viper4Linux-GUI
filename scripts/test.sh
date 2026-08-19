#!/usr/bin/env bash
set -e

# Viper4Linux-GUI Test Runner Script
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TEST_DIR="${PROJECT_DIR}/tests"

echo "=== Building and Running Viper4Linux-GUI Tests ==="
echo "Test Directory: ${TEST_DIR}"

cd "${TEST_DIR}"

qmake "${TEST_DIR}/tests.pro"
make -j"$(nproc)"

echo ""
echo "=== Running Tests ==="
"${TEST_DIR}/v4l_tests" "$@"

echo ""
echo "=== All Tests Passed! ==="
