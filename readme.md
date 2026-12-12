# BICPU

A small, toy CPU emulator written in modern C++ (C++17). It models a minimal processor with registers and memory, an instruction sequence built via a fluent/chainable API.

## Project layout

| File | Purpose |
|------|---------|
| `BICPU.cpp` | Entry point / demo program. |
| `Command.hpp` / `Command.cpp` | Instruction classes (`mov`, `add`, `hlt`) and the `Command` interface. |
| `Operands.hpp` / `Operands.cpp` | Operand hierarchy: `OpT`, `RegOp`, `MemOp`, `ConstOp`, and predefined register/memory handles. |
| `InstructionSequence.hpp` | Program container, builder methods, and program counter. |
| `Processor.hpp` / `Processor.cpp` | CPU state (registers/memory), execution loop, and operand access helpers. |

## Building

The project is built with a `Makefile` (requires a C++17-capable compiler).

### Usage

```bash
make        # build the binary
make run    # build (if needed) and run the demo program
make clean  # remove build artifacts, stored in /build folder
```

## Instruction set

| Instruction | Signature | Semantics |
|-------------|-----------|-----------|
| `mov`  | `mov(const OpT& dest, const OpT& src)` | `dest = src` (cannot be memory-to-memory) |
| `mov`  | `mov(const OpT& dest, dataT literal)` | `dest = literal` |
| `add`  | `add(const RegOp& dest, const OpT& addend)` | `dest = dest + addend` |
| `add`  | `add(const RegOp& dest, dataT literal)` | `dest = dest + literal` |
| `hlt`  | `hlt()` | Halts the processor |

## Operands

- `r0` … `r3` — four general-purpose registers.
- `m0` … `m15` — sixteen memory cells.
- Integer literals — accepted wherever an `OpT` is expected; the builder creates and owns the backing `ConstOp`.