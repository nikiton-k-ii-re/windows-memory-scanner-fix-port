# Windows Memory Scanner Lab

## Overview

This is a small C++ lab for learning how Windows process memory scanning works. The scanner attaches to a local test process, walks readable memory regions, reads raw bytes, interprets them as typed values, and can edit memory at a chosen address.

Modded by n1kiton, addef buffer save and russian language

The project is meant for controlled local testing with the included `test-target` program.

## Features

- Open a target process by PID
- Enumerate readable memory regions with `VirtualQueryEx`
- Read memory with `ReadProcessMemory`
- Scan for exact `int`, `float`, `double`, and string values
- Run unknown initial scans for numeric types
- Filter scan results by changed, unchanged, or changed-to value
- Edit memory manually by address
- Edit a current scan match by index
- Verify writes by reading the value back

## How It Works

The scanner asks Windows for a handle to the target process, then uses `VirtualQueryEx` to find committed readable memory regions. Each readable region is copied into a local buffer with `ReadProcessMemory`.

For exact scans, the scanner compares bytes in the buffer against the value the user entered. For unknown scans, it saves snapshots of values so later scans can compare whether each address changed or stayed the same.

Memory edits use `WriteProcessMemory`, then immediately read the same address again to confirm the write.

## Build

Build the scanner project:

```bash
cd memory-scanner
cmake --build cmake-build-debug --target memory_scanner
```

Build the test target project:

```bash
cd test-target
cmake --build cmake-build-debug --target test_target
```

You can also build both projects from CLion.

## Demo Workflow

1. Run `test_target`.
2. Copy the printed process ID.
3. Run `memory_scanner`.
4. Enter the target PID.
5. Choose `2) Initial exact scan`.
6. Select `int` and scan for `100`.
7. In `test_target`, choose the test change option.
8. In `memory_scanner`, choose `4) Next scan - changed`.
9. Edit a result by address or by match index.
10. Reprint values in `test_target` to confirm the change.

## Limitations

- This is a learning project, not a full memory analyzer.
- Float and double exact scans can miss values because decimals are stored as binary approximations.
- Unknown initial scans are only implemented for numeric types.
- The scanner reads whole regions at once, which is simple but not ideal for very large processes.
- It does not handle protected processes, anti-cheat systems, or kernel memory.
