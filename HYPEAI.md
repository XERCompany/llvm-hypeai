# llvm-hypeai — LLVM/Clang port for HypeAI OS

This is LLVM/Clang with first-class support for the HypeAI OS target
(`x86_64-unknown-hypeai`).

HypeAI OS is a proprietary operating system (XERCompany/hypeaios) with
no POSIX layer and no syscall interface: userland programs interact
with the kernel through the proprietary service-gate channel ABI
(`int 0xF0`; close/putc/getc/uptime/random/write). Targeting HypeAI OS
therefore means freestanding code generation plus the `__hypeai__`
platform contract — the same contract XER's `XER_HYPEAICORE` layer
(XERCompany/XER) builds against.

## Port surface (wave 1)

- `llvm/TargetParser`: `Triple::HypeAI` OS type; the triple
  `x86_64-unknown-hypeai` parses and round-trips.
- `clang/Basic/Targets`: `HypeAITargetInfo` — predefined macros
  `__hypeai__=1`, `__HYPEAI__=1`, `XER_HYPEAICORE_TARGET=1`; x86_64
  target allocation.
- Default object format ELF, no unix/POSIX macros.

## Roadmap

- clang Driver toolchain (`ToolChains/HypeAI`) — freestanding flags,
  no libc linking, static-only.
- compiler-rt builtins for x86_64-hypeai (freestanding subset).
- LLVM libc or HypeAICore runtime startup (crt0) over the channel ABI.
- XER_HYPEAICORE userland validation against hypeai-os HXU loader.
