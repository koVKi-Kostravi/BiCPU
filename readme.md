# BICPU

A small, toy CPU emulator written in modern C++ (C++17). It models a minimal processor with registers and memory, an instruction sequence built via a fluent/chainable API, and a hook that logs the full execution trace.

## Building

The project is built with a `Makefile` (requires a C++17-capable compiler).

### Usage

```bash
make        # build the binary
make run    # build (if needed) and run the demo program
make clean  # remove build artifacts, stored in /build folder
```

## Instruction set

### Core instructions

| Instruction | Signature | Semantics |
|-------------|-----------|-----------|
| `mov`  | `mov(const OpT& dest, const OpT& src)` | `dest = src` (cannot be memory-to-memory) |
| `mov`  | `mov(const OpT& dest, dataT literal)` | `dest = literal` |
| `add`  | `add(const RegOp& dest, const RegOp& addend)` | `dest = dest + addend` |
| `add`  | `add(const RegOp& dest, dataT literal)` | `dest = dest + literal` |
| `jmp`  | `jmp(const OpT& condition, std::ptrdiff_t amount)` | If `condition == 0`, move the instruction pointer by `amount`; otherwise advance by 1 |
| `jmp`  | `jmp(std::ptrdiff_t amount)` | Unconditional jump by `amount` (implemented as a `jmp` with a constant `0` condition) |
| `hlt`  | `hlt()` | Halts the processor |
| `cmt`  | `cmt(std::string msg)` | Comment; no effect on execution, only appears in the trace |

### Composite instructions (builder-only)

These are provided by `ProgramBuilder` and expand into multiple processor instructions. They are convenient control-flow primitives:

| Instruction | Signature | Semantics |
|-------------|-----------|-----------|
| `jmp_not` | `jmp_not(const OpT& condition, std::ptrdiff_t amount)` | Jump by `amount` if `condition != 0` (implemented as two `jmp`s) |
| `if_else` | `if_else(const OpT& condition, ProgramBuilder& if_true, ProgramBuilder& if_false)` | Execute `if_true` when `condition == 0`, otherwise `if_false` |
| `while_not_do` | `while_not_do(const OpT& condition, ProgramBuilder& action)` | Repeat `action` while `condition != 0` |

## Operands

- `r0` … `r3` — four general-purpose registers (writable).
- `m0` … `m15` — sixteen memory cells (writable).
- Integer literals — accepted wherever an `OpT` is expected; the builder creates and owns the backing `ConstOp`.

Operands are exposed as pre-defined inline constants (`RegOp`, `MemOp`); constants are created implicitly by the builder from integer literals and owned by the `ProgramBuilder` that created them, and then transfered to `Processor` with program itself.

## Execution model

`Processor::run()` executes the instruction sequence sequentially. Before each instruction, a `ProcessorHook` records the current command, register state, memory state, and instruction pointer position. The resulting trace can be printed with `Processor::print()`.

The processor stops when:

- A `hlt` instruction is executed, or
- The instruction pointer moves out of bounds of the program sequence.


