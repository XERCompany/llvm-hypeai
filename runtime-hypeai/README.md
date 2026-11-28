# runtime-hypeai

HypeAI OS target runtime for the llvm-hypeai toolchain. HypeAI OS has
**no C standard library and never will** — userland programs (`.hxer`,
ring3) are written in HypeAICode++ (hcpp) and talk to the kernel only
through the proprietary channel ABI (`int 0xF0`, no syscalls by design).

This directory contains the minimal target-side runtime the compiler
itself needs:

- `src/crt0.asm` — `_start` entry for `.hxer` programs: aligns the
  stack, calls `main`, terminates the process through channel op 1
  (close). HypeAI processes exit by closing; there is no exit status.
- `src/builtins.c` — `memcpy`/`memmove`/`memset`/`memcmp`. These are
  NOT libc: clang/llvm emit calls to them implicitly for aggregate
  copies and initialization even in fully freestanding code with zero
  includes. They are the mandatory compiler runtime surface. Neither file includes anything - not even stddef.h/stdint.h: all types come from predefined compiler macros.
- `include/hypeai_channel.h` — the channel ABI primitives (ops 1-8:
  close/putc/getc/uptime/random/write/alloc/free). hcpp builds its
  userland surface on top of these primitives; nothing here is std.

Everything above this layer — allocation, strings, containers, I/O —
is HypeAICode++, not C runtime.
