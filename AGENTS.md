# AGENTS.md

Guidance for coding agents and new contributors working on cllm, a 32-bit x86 Multiboot unikernel written in freestanding C that serves an OpenAI-style HTTP API.

## Build and test

These are the commands CI runs (`.github/workflows/build.yml` on `ubuntu-latest`, checked out with submodules, with `gcc gcc-multilib g++ cmake make qemu-system-x86` installed):

```bash
make                                   # release kernel: build/kernel.bin (-O2 -Wall -Wextra -Werror)
make test                              # host-side unit tests (tests/host/run_tests.sh)
make test-llama                        # builds the llama.cpp submodule on the host; needs `git submodule update --init`
make smoke-test                        # boots the kernel in QEMU (tests/qemu/smoke_test.sh)
python3 tests/integration/http_smoke.py  # boots in QEMU and calls the HTTP endpoints
```

Other targets: `make debug`, `make run` (QEMU, host port 8080 forwarded), `make run-vga`, `make run-debug` (GDB on :1234), `make clean`, `make help`.

There is no formatter or linter configuration. Match the style of the file you are editing. Release builds use `-Werror`, so a new warning breaks the build.

## Layout

- `src/boot.S`: Multiboot entry. `src/kernel.c`: kernel main, VGA and serial output.
- `src/allocator.c`, `src/memory.c`: heap. `src/string.c`, `src/safestring.c`: the libc subset.
- `src/http.c` (HTTP parser), `src/api.c` and `src/api_v1.c` (routing and the `/v1/*` endpoints), `src/json.c` (JSON tokenizer, parser and writer).
- `src/llm.c`: placeholder tokenize/generate. `src/llm.cpp`: llama.cpp bridge, not linked into the kernel yet.
- `src/network.c` (poll loop) and `src/network/` (PCI, e1000 driver, ARP, IP, TCP).
- `include/`: headers. `build/`: build scripts and `linker.ld`.
- `tests/host`, `tests/qemu`, `tests/integration`, `tests/llama`: see the commands above.
- `llama.cpp/`: git submodule. `documentation/`: MkDocs sources.

## Conventions

- Freestanding C: there is no host libc in the kernel. Use the functions in `include/string.h` and `include/safestring.h`; use `safe_strcpy`/`safe_strcat` with an explicit destination size for string copies.
- API errors go through `build_error_response` in `src/api_v1.c`, which writes an OpenAI-style error body.
- Code that does not depend on hardware (allocator, strings, JSON) can be unit-tested on the host; add tests under `tests/host/` and wire them into `tests/host/run_tests.sh`.

## What not to touch

- Don't update the `llama.cpp` submodule pointer unless the issue asks for it.
- Don't commit build output (`build/*.o`, `build/kernel.bin`).
- Don't change the boot path or `build/linker.ld` as a side effect of another change.

## Picking work

Open work is on the [local-llm-net roadmap board](https://github.com/orgs/local-llm-net/projects/1). Issues labelled `agent-ready` name the files involved and list when the work is done; `good first issue` marks small, self-contained items. Comment on an issue before starting, and link it from your PR. The general contributor guide is in [CONTRIBUTING.md](CONTRIBUTING.md).
