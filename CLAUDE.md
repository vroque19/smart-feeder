# smart-feeder

Firmware for the Maxim MAX78000 (EvKit_V1 board), built with the Maxim MSDK and
`arm-none-eabi-gcc`. Build system is the MSDK Makefile (`Makefile` + `project.mk`).

- `MAXIM_PATH` = `/home/vroque/MaximSDK`
- Target: `MAX78000`, board: `EvKit_V1`
- Cross-compiler: `/home/vroque/MaximSDK/Tools/GNUTools/10.3/bin/arm-none-eabi-gcc`

## Build

```bash
make -j$(nproc)          # build -> build/max78000.elf
make clean               # remove build/
```

## IDE / IntelliSense (clangd)

This project uses **clangd** for code intelligence, not the Microsoft C/C++
extension. clangd ignores `.vscode/c_cpp_properties.json` and all `C_Cpp.default.*`
settings — it only reads `compile_commands.json`, `.clangd`, and `clangd.arguments`.

Three pieces make it work:

1. **`compile_commands.json`** — the compilation database clangd depends on.
   It is generated (not hand-written) and is git-ignored because it contains
   machine-absolute paths. Regenerate it with `bear` whenever sources or include
   dirs change:
   ```bash
   make clean && bear -- make -j$(nproc)
   ```

2. **`.clangd`** (tracked in git) — strips `arm-none-eabi-gcc` flags that clang
   doesn't understand, so clangd doesn't emit "unknown argument" noise:
   ```yaml
   CompileFlags:
     Remove:
       - -fsingle-precision-constant
       - -fno-isolate-erroneous-paths-dereference
       - -Wa,*
   ```

3. **`.vscode/settings.json` → `clangd.arguments`** (git-ignored, per-machine) —
   `--query-driver` lets clangd interrogate the ARM cross-compiler and adopt its
   system include paths (`<stdint.h>`, `<stdio.h>`, etc.) and the correct target:
   ```json
   "clangd.arguments": [
       "--query-driver=/home/vroque/MaximSDK/Tools/GNUTools/**/bin/arm-none-eabi-*",
       "--background-index",
       "--clang-tidy"
   ]
   ```

Because `.vscode/` is git-ignored, a fresh clone needs its own
`.vscode/settings.json` with the `clangd.arguments` above (adjust the path to the
local `MAXIM_PATH`). `.clangd` is portable and travels with the repo.

Verify the setup without opening VS Code:
```bash
clangd --check=main.c --query-driver='/home/vroque/MaximSDK/Tools/GNUTools/**/bin/arm-none-eabi-*'
# expect: "All checks completed, 0 errors"
```

After regenerating the DB or changing config, run **`clangd: Restart language
server`** in VS Code.

### Note on the Microsoft C/C++ extension

`.vscode/c_cpp_properties.json` + `.vscode/settings.json` also carry a full MS
C/C++ extension config. That config drives IntelliSense off `${config:MAXIM_PATH}`,
so `MAXIM_PATH` must be defined as a top-level key in `.vscode/settings.json`
(it is). Only relevant if you switch off clangd.
