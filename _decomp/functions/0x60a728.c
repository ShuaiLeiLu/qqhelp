// rea decompile_all
// name: FUN_0060a728
// address: 0x60a728
// body: available
// range: 0x60a728-0x60a75a inclusive
// range: 0x60a870-0x60a901 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060a728(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  code *local_1c;
  int local_18;
  int local_10;
  int local_c;
  
  local_1c = (code *)0x0;
  local_18 = 0;
  iVar2 = *(int *)(param_1 + 0x14);
  switch(*(char *)(iVar2 + 0x45d)) {
  case '\0':
  case '\x03':
    switch(*(undefined1 *)(iVar2 + 0x45c)) {
    case 1:
    case 4:
    case 8:
      local_1c = (code *)0x60a558;
      local_18 = param_1;
      break;
    case 2:
      if (*(char *)(iVar2 + 0x45d) == '\x03') {
        local_1c = FUN_0060a5a8;
        local_18 = param_1;
      }
      else {
        local_1c = FUN_0060a568;
        local_18 = param_1;
      }
      break;
    case 0x10:
      local_1c = FUN_0060a5e8;
      local_18 = param_1;
    }
    break;
  case '\x02':
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_1c = FUN_0060a4ac;
      local_18 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_1c = FUN_0060a500;
      local_18 = param_1;
    }
    break;
  case '\x04':
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_1c = FUN_0060a6dc;
      local_18 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_1c = FUN_0060a700;
      local_18 = param_1;
    }
    break;
  case '\x06':
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_1c = FUN_0060a604;
      local_18 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_1c = (code *)0x60a670;
      local_18 = param_1;
    }
  }
  local_10 = *(int *)(iVar2 + 0x448) * (*(int *)(param_1 + 0x1c) + -1) + *(int *)(iVar2 + 0x44c);
  local_c = *(int *)(iVar2 + 0x450);
  iVar2 = *(int *)(param_1 + 0x1c);
  do {
    iVar1 = FUN_00609a60(param_1,param_3,
                         *(undefined4 *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4),
                         param_4,param_1 + 0x4c,*(int *)(param_1 + 0x20) + 1);
    if (iVar1 == 0) {
      return;
    }
    FUN_0060a904(param_1);
    (*local_1c)(local_18,*(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + 1,local_10
                ,local_c);
    *(byte *)(param_1 + 0x48) = *(byte *)(param_1 + 0x48) ^ 1;
    local_10 = local_10 - *(int *)(*(int *)(param_1 + 0x14) + 0x448);
    local_c = local_c + *(int *)(param_1 + 0x18);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

