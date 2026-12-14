#!/bin/bash
# Build the llama.cpp CPU backend for host-side API validation.
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
LLAMA_DIR="${PROJECT_ROOT}/llama.cpp"
BUILD_DIR="${PROJECT_ROOT}/build/llama-host"

echo "Building llama.cpp CPU backend (host) ..."
mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

# The pinned llama.cpp revision relies on <cstdint> being pulled in
# transitively (src/llama-mmap.h uses uint32_t without including it), which
# GCC 15's libstdc++ no longer does. Force-include it rather than patching or
# bumping the submodule.
cmake "${LLAMA_DIR}" \
    -DCMAKE_CXX_FLAGS="-include cstdint" \
    -DLLAMA_BUILD_TESTS=OFF \
    -DLLAMA_BUILD_EXAMPLES=OFF \
    -DLLAMA_BUILD_SERVER=OFF \
    -DGGML_CUDA=OFF \
    -DGGML_METAL=OFF \
    -DGGML_VULKAN=OFF \
    -DGGML_OPENCL=OFF \
    -DGGML_SYCL=OFF \
    -DCMAKE_BUILD_TYPE=Release

make -j"$(nproc)" llama ggml

echo "llama.cpp host library built in ${BUILD_DIR}."
