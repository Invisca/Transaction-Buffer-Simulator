# Transaction Buffer Simulator

A C++ console simulator for a simplified CPU transaction/store buffer. It models store-to-load forwarding using address-based memory.

## Features

- Fixed-size integer memory array with 256 addresses
- Four simple registers: `R1`, `R2`, `R3`, `R4`
- Supported instructions:
  - `MOV register value`
  - `STORE register address`
  - `LOAD register address`
  - `COMMIT`
- `MOV` loads an immediate value into a register
- Stores enter a transaction buffer instead of writing directly to memory
- Loads search the transaction buffer from newest to oldest before reading memory
- Commits write the oldest pending store to memory
- If the buffer is full, the simulator commits the oldest store before adding the new one
- Cycle-by-cycle trace output
- Memory Watch list showing committed values for every address used by LOAD or STORE
- Final statistics

## Project Structure

```text
include/
  Instruction.h
  InstructionParser.h
  Memory.h
  RegisterFile.h
  Simulator.h
  TransactionBuffer.h
src/
  Instruction.cpp
  InstructionParser.cpp
  Memory.cpp
  RegisterFile.cpp
  Simulator.cpp
  TransactionBuffer.cpp
  main.cpp
traces/
  basic_forwarding.txt
  load_from_memory.txt
  multiple_stores.txt
  buffer_full.txt
  commit_behavior.txt
  main_demo.txt
Makefile
README.md
```

## Compile and Run

With `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o simulator
./simulator
```

On Windows PowerShell, run:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o simulator.exe
.\simulator.exe
```

If `make` is installed, use the included standard `Makefile`:

```bash
make
make run
```

You do not need to pass a custom makefile name. Since the file is named `Makefile`, the plain `make` command finds it automatically.

## Running Trace Files

The program still runs the built-in hard-coded test traces when no file is provided:

```powershell
.\simulator.exe
```

You can also run one `.txt` trace file:

```powershell
.\simulator.exe traces\main_demo.txt
```

On Linux/macOS:

```bash
./simulator traces/main_demo.txt
```

Trace files use the same simple assembly-like format:

```text
MOV R1 111
STORE R1 10
LOAD R2 10
COMMIT
LOAD R3 10
```

The `traces/` folder includes:

```text
basic_forwarding.txt
load_from_memory.txt
multiple_stores.txt
buffer_full.txt
commit_behavior.txt
main_demo.txt
```

## Where the Hard-Coded Trace Lives

The first instruction trace is in `src/main.cpp`:

```cpp
std::vector<std::string> basicForwarding = {
    "MOV R1 111",
    "STORE R1 10",
    "LOAD R2 10"
};
```

Edit those string traces to try different instruction sequences. They are written this way so the same pseudo-assembly format can later be moved into `.txt` trace files.
