# MSVC 14.10 C2 runtime tracing on Wine

This note records the working debugger setup used while investigating `EclRunContext::get_int_arg_given_value`. It is a compiler-analysis aid; it does not claim that the target function's work-item has been isolated yet.

## Launch path

Use the repository's shared Wine runtime wrapper when starting `winedbg`:

```python
from shared_runtime import command
cmd = command('wine', 'winedbg', '--gdb', '--no-start', '--port', str(port),
              tc.winpath(tc.BIN / 'link.exe'), '@' + tc.winpath(response_file))
```

Use `toolchain.environment()` for the child environment. A direct system `winedbg` invocation with only `toolchain.environment()` hung in this environment; the shared runtime wrapper is the known-working path. A focused link response with `/CGTHREADS:1` makes the trace deterministic and avoids a full cold replay.

## Runtime address mapping

The C2 Ghidra project uses preferred image base `0x50d60000`, with `.text` RVA `0x1000` (Ghidra `.text` start `0x50d61000`). Under the repository Wine runtime, the actual C2 `.text` start was observed as `0x77371000`, so the runtime image base is `0x77370000`.

Map a Ghidra VA to the running C2 process with:

```text
runtime_va = 0x77370000 + (ghidra_va - 0x50d60000)
```

For example, `FUN_50f1240e` (pre-register-allocation SSA pass) runs at `0x7752240e` and was successfully hit in GDB.

Do not derive the runtime base from `info sharedlibrary` in this setup: it exposed the preferred image base and produced inaccessible breakpoints. After C2 loads, use GDB `info files` and parse the runtime `.text` range whose line names `c2.dll`; subtract the `.text` RVA `0x1000` to obtain the runtime image base. `maintenance info sections ALLOBJ` did not provide the loaded DLL sections in the same way here.

## Confirmed runtime observations

- C2 loads from the pinned MSVC 14.10.25017 toolchain DLL.
- `FUN_50f1240e` is reached during the link and its backtrace includes `FUN_50eaf9ed`, `FUN_50eadc7f`, `FUN_50f38911`, and `FUN_50f377c2`.
- The `ecx` context at that pass contains the expanded linker command line, a source-file table, PDB-related metadata, and a linked work-item list.
- The source-file table includes `src/EclRunContext.cpp`; the link metadata includes `EclRunContext.pdb`.
- The first command-line input shown in the trace is `AnmPrimitives.obj`. The work-item list currently exposes two nodes. These observations do **not** yet prove which node represents `get_int_arg_given_value`.

The trace artifacts are retained under `.analysis/ecl-argument-input/`, especially `c2-function-list.txt`, `c2-ecl-workitem-fixed.gdb.log`, and `trace-c2-ecl-workitem-fixed.log`. They are ignored analysis artifacts, not production inputs.

## Next step

Correlate the C2 function/work-item node with its source-file-table entry or function symbol. The presence of `EclRunContext.cpp` in the global file table is insufficient. Once the node is identified, capture its SSA/liveness state at `FUN_50f1240e` and compare the target's separate `value*8+4` index calculation with the candidate's folded base/index calculation.
