// rea decompile_all
// name: FUN_00402444
// address: 0x402444
// body: available
// range: 0x402444-0x40258b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_00402444(uint param_1)

{
  uint *puVar1;
  char cVar2;
  uint uVar3;
  uint *local_14;
  
  while (local_14 = DAT_00788610, (int)DAT_00788610[2] < (int)param_1) {
    local_14 = DAT_00788618;
    uVar3 = DAT_00788618[2];
    if ((int)param_1 <= (int)uVar3) break;
    DAT_00788618[2] = param_1;
    do {
      local_14 = (uint *)local_14[1];
    } while ((int)local_14[2] < (int)param_1);
    DAT_00788618[2] = uVar3;
    if (local_14 != DAT_00788618) {
      DAT_00788618 = local_14;
      break;
    }
    if (((int)param_1 < 0x1001) &&
       (local_14 = (uint *)FUN_0040240c(param_1), local_14 != (uint *)0x0)) break;
    cVar2 = FUN_004023ac(param_1);
    puVar1 = DAT_00788620;
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    if ((int)param_1 <= DAT_0078861c) {
      DAT_0078861c = DAT_0078861c - param_1;
      if (DAT_0078861c < 0xc) {
        param_1 = param_1 + DAT_0078861c;
        DAT_0078861c = 0;
      }
      DAT_00788620 = (uint *)((int)DAT_00788620 + param_1);
      *puVar1 = param_1 | 2;
      _DAT_007885b4 = _DAT_007885b4 + 1;
      _DAT_007885b8 = _DAT_007885b8 + (param_1 - 4);
      return puVar1 + 1;
    }
  }
  FUN_00401f08(local_14);
  uVar3 = local_14[2];
  if ((int)(uVar3 - param_1) < 0xc) {
    if (local_14 == DAT_00788618) {
      DAT_00788618 = (uint *)local_14[1];
    }
    *(uint *)((int)local_14 + uVar3) = *(uint *)((int)local_14 + uVar3) & 0xfffffffe;
  }
  else {
    FUN_004021dc((int)local_14 + param_1,uVar3 - param_1);
    uVar3 = param_1;
  }
  *local_14 = uVar3 | 2;
  _DAT_007885b4 = _DAT_007885b4 + 1;
  _DAT_007885b8 = _DAT_007885b8 + (uVar3 - 4);
  return local_14 + 1;
}

