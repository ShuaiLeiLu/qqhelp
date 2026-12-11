// rea decompile_all
// name: FUN_0060b110
// address: 0x60b110
// body: available
// range: 0x60b110-0x60b13e inclusive
// range: 0x60b15b-0x60b2b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060b110(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int local_24;
  int local_20;
  byte abStack_1c [8];
  code *local_14;
  int local_10;
  
  local_14 = (code *)0x0;
  local_10 = 0;
  iVar2 = *(int *)(param_1 + 0x14);
  switch(*(undefined1 *)(iVar2 + 0x45d)) {
  case 0:
  case 3:
    cVar1 = *(char *)(iVar2 + 0x45c);
    if (((cVar1 == '\x01') || (cVar1 == '\x04')) || (cVar1 == '\b')) {
      local_14 = (code *)&LAB_0060afd4;
      local_10 = param_1;
    }
    else if (cVar1 == '\x10') {
      local_14 = FUN_0060afe4;
      local_10 = param_1;
    }
    break;
  case 2:
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_14 = FUN_0060af30;
      local_10 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_14 = (code *)&LAB_0060af7c;
      local_10 = param_1;
    }
    break;
  case 4:
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_14 = FUN_0060b0c0;
      local_10 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_14 = FUN_0060b0e4;
      local_10 = param_1;
    }
    break;
  case 6:
    if (*(char *)(iVar2 + 0x45c) == '\b') {
      local_14 = (code *)&LAB_0060b004;
      local_10 = param_1;
    }
    else if (*(char *)(iVar2 + 0x45c) == '\x10') {
      local_14 = (code *)&LAB_0060b05c;
      local_10 = param_1;
    }
  }
  local_24 = *(int *)(iVar2 + 0x448) * (*(int *)(param_1 + 0x1c) + -1) + *(int *)(iVar2 + 0x44c);
  local_20 = *(int *)(iVar2 + 0x450);
  iVar2 = *(int *)(param_1 + 0x1c);
  do {
    (*local_14)(local_10,local_24,*(undefined4 *)(param_1 + 0x3c),local_20);
    abStack_1c[0] = FUN_0060b8f4(param_1);
    FUN_0060ae70(param_1,param_3,abStack_1c,1);
    FUN_0060ae70(param_1,param_3,*(undefined4 *)(param_1 + 0x28 + (uint)abStack_1c[0] * 4),
                 *(undefined4 *)(param_1 + 0x20));
    local_24 = local_24 - *(int *)(*(int *)(param_1 + 0x14) + 0x448);
    local_20 = local_20 + *(int *)(param_1 + 0x18);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_0060aec4(param_1,param_3);
  return;
}

