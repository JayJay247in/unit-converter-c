# Unit Converter in C

> **C Projects Series — Project #5 (Beginner-Intermediate)**  
> A fully functional console-based unit converter with 80+ conversions across 8 categories, built using function pointer tables, modular design, input validation, and a conversion history log.

---

## What This Project Covers

| Concept | Where It's Used |
|---|---|
| Function pointers | `Conversion` struct stores `float (*convert)(float)` |
| Struct arrays as lookup tables | `Conversion table[]` replaces all switch statements |
| Modular function design | One pure function per conversion formula |
| `sizeof` / `COUNT` macro | Automatically counts table entries at compile time |
| Floating-point math | All formulas use `float` with precision constants |
| Generic category runner | `run_category()` handles ALL 8 categories with one function |
| Conversion history | Circular buffer keeps last 20 results in memory |
| Input validation | `scanf` return-value checking + range guards |
| Nested menus | Main category menu → sub-option list per category |
| `#define` constants | `MAX_HISTORY`, `LINE`, `COUNT(arr)` for clean code |

---

## Features

- **80 conversions** across 8 categories — no repetitive switch blocks
- **Function pointer table** — each category is an array of `Conversion` structs; adding a new conversion is one line
- **Generic runner** — `run_category()` handles every category identically; new categories require zero changes to `main()`
- **Conversion history** — stores last 20 conversions in a circular buffer; viewable from the menu any time
- **Precise output** — `%.6g` format shows up to 6 significant digits, dropping trailing zeros automatically
- **Input validation** — invalid text input handled without crashing; out-of-range choices rejected cleanly
- **Cross-platform** — works on Linux, macOS, and Windows

---

## Categories and Conversions

| # | Category | Count | Sample Conversions |
|---|---|---|---|
| 1 | Temperature | 8 | C/F/K all pairs, Rankine |
| 2 | Length | 14 | km/mi, m/ft, in/cm, nautical miles |
| 3 | Weight | 12 | kg/lb, g/kg, tonnes, oz, stones |
| 4 | Speed | 8 | km/h, mph, m/s, knots |
| 5 | Area | 8 | m2/ft2, hectares/acres, km2/mi2 |
| 6 | Volume | 10 | L/gal, mL/L, cups, tbsp, pints |
| 7 | Time | 10 | sec, min, hr, days, weeks, years |
| 8 | Data Storage | 10 | B/KB/MB/GB/TB, bits/bytes |

---

## Project Structure

```
unit-converter-c/
├── converter.c       # Full source code (single file)
└── README.md         # This file
```

No data files generated — this project runs entirely in memory.

---

## How to Compile and Run

### Requirements
- GCC compiler

### Linux / macOS
```bash
gcc converter.c -o converter -Wall
./converter
```

### Windows (MinGW)
```bash
gcc converter.c -o converter.exe -Wall
converter.exe
```

---

## Example Session

```
------------------------------------------------------------
   UNIT CONVERTER  (C Project #5)  -- 50+ Conversions
------------------------------------------------------------
  [1]  Temperature  (8 conversions)
  [2]  Length       (14 conversions)
  ...
  Choice: 1

  [ 1]  Celsius to Fahrenheit
  ...
  Choice (0 to go back): 1
  Enter value (C): 25

--------------------------------------------
  25 C  =  77 F
--------------------------------------------
  (Celsius to Fahrenheit)
```

---

## Key Concepts Explained

### Function Pointer Table — the Core Architecture
Instead of a massive `switch` for every category, each conversion is a struct with a function pointer:
```c
typedef struct {
    const char *label;
    const char *from_unit;
    const char *to_unit;
    float (*convert)(float);   // pointer to the conversion function
} Conversion;
```
A full category is an array of these:
```c
Conversion temp_conversions[] = {
    { "Celsius to Fahrenheit", "C", "F", celsius_to_fahrenheit },
    { "Fahrenheit to Celsius", "F", "C", fahrenheit_to_celsius },
};
```
To add a new conversion: write one function, add one line to the table. Done.

### One Generic Runner for All 8 Categories
```c
void run_category(const char *name, Conversion table[], int count) {
    // print numbered list from table
    // read choice
    // call: table[choice - 1].convert(value)
    // save to history
}
```
`main()` just calls `run_category("TEMPERATURE", temp_conversions, COUNT(temp_conversions))`. The same function handles all 8 categories — this is the open/closed principle: open to extension, closed to modification.

### COUNT Macro — No Hardcoded Array Sizes
```c
#define COUNT(arr) (int)(sizeof(arr) / sizeof(arr[0]))
```
Divides total array bytes by one element's bytes to get the count. Add or remove entries and the count updates automatically at compile time.

### Circular Buffer for History
```c
if (history_count < MAX_HISTORY) {
    history[history_count++] = entry;
} else {
    for (int i = 0; i < MAX_HISTORY - 1; i++)
        history[i] = history[i + 1];
    history[MAX_HISTORY - 1] = entry;
}
```
Fixed memory usage regardless of how many conversions are done. Same pattern used in OS kernel log buffers and ring queues.

---

## How to Add a New Conversion (30 Seconds)

1. Write the function:
```c
float furlongs_to_meters(float v) { return v * 201.168f; }
```
2. Add one line to the table:
```c
{ "Furlongs to Meters", "fur", "m", furlongs_to_meters },
```
The menu, runner, and history all update automatically — nothing else to change.

---

## Concepts Practiced (Roadmap Reference)

1. ✅ Function pointers — stored in struct, called through table index
2. ✅ Struct arrays as data-driven lookup tables
3. ✅ One pure function per conversion — zero mixed logic
4. ✅ Generic `run_category()` — works for any Conversion array
5. ✅ `COUNT(arr)` macro — compile-time array sizing
6. ✅ Floating-point math — precision constants (e.g. `0.621371f`)
7. ✅ Conversion history — circular buffer with `MAX_HISTORY` cap
8. ✅ Input validation — `scanf` return checking + range guards
9. ✅ Nested menus — main menu to category sub-menu
10. ✅ Modular code — 80+ single-purpose functions, each 1-3 lines

---

## What's New Compared to Project #4

| Feature | Project #4 (Bank) | Project #5 (Converter) |
|---|---|---|
| Control flow | `switch` for every operation | Function pointer table — no switch |
| Adding new features | Edit switch, add case | Add one line to a table |
| Code architecture | Procedural menu routing | Data-driven table design |
| Memory pattern | Binary file persistence | In-memory circular buffer |
| Key new concept | `fseek` targeted file write | Function pointers in structs |

---

## Next Project in the Series

**Project #6 — Library Management System**  
Introduces: multiple related structs (books + members), issue/return logic, due-date tracking with `time.h`, fine calculation, and more complex search and sort operations.

---

## Author

Built as part of a hands-on C programming learning series.  
Focus: system-level thinking, memory awareness, and real-world problem solving.