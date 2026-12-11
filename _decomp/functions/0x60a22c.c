// rea decompile_all
// name: FUN_0060a22c
// address: 0x60a22c
// body: available
// range: 0x60a22c-0x60a25e inclusive
// range: 0x60a27b-0x60a2c8 inclusive
// range: 0x60a2ea-0x60a4ab inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060a22c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int *local_30;
  int *local_2c;
  int *local_28;
  code *local_24;
  int local_20;
  int local_18;
  int local_14;
  int local_10;
  char local_9;
  
  local_24 = (code *)0x0;
  local_20 = 0;
  iVar3 = *(int *)(param_1 + 0x14);
  switch(*(char *)(iVar3 + 0x45d)) {
  case '\0':
  case '\x03':
    switch(*(undefined1 *)(iVar3 + 0x45c)) {
    case 1:
    case 4:
    case 8:
      local_24 = (code *)&LAB_00609df8;
      local_20 = param_1;
      break;
    case 2:
      if (*(char *)(iVar3 + 0x45d) == '\x03') {
        local_24 = (code *)&LAB_00609ec8;
        local_20 = param_1;
      }
      else {
        local_24 = FUN_00609f4c;
        local_20 = param_1;
      }
      break;
    case 0x10:
      local_24 = (code *)&LAB_00609fd4;
      local_20 = param_1;
    }
    break;
  case '\x02':
    if (*(char *)(iVar3 + 0x45c) == '\b') {
      local_24 = (code *)&LAB_00609ce4;
      local_20 = param_1;
    }
    else if (*(char *)(iVar3 + 0x45c) == '\x10') {
      local_24 = FUN_00609d6c;
      local_20 = param_1;
    }
    break;
  case '\x04':
    if (*(char *)(iVar3 + 0x45c) == '\b') {
      local_24 = (code *)&LAB_0060a178;
      local_20 = param_1;
    }
    else if (*(char *)(iVar3 + 0x45c) == '\x10') {
      local_24 = (code *)&LAB_0060a1d0;
      local_20 = param_1;
    }
    break;
  case '\x06':
    if (*(char *)(iVar3 + 0x45c) == '\b') {
      local_24 = (code *)&LAB_0060a01c;
      local_20 = param_1;
    }
    else if (*(char *)(iVar3 + 0x45c) == '\x10') {
      local_24 = FUN_0060a0c8;
      local_20 = param_1;
    }
  }
  local_9 = '\0';
  local_28 = &DAT_00785408;
  local_2c = &DAT_00785440;
  local_30 = &DAT_007853ec;
  piVar4 = &DAT_00785424;
  do {
    iVar3 = *local_2c;
    iVar1 = (*(int *)(param_1 + 0x18) - *local_28) + iVar3 + -1;
    uVar2 = FUN_00608358(iVar1 / iVar3,
                         CONCAT31((int3)((uint)(iVar1 % iVar3) >> 8),
                                  *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x45d)),
                         CONCAT31((int3)((uint)iVar3 >> 8),
                                  *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x45c)));
    *(undefined4 *)(param_1 + 0x20) = uVar2;
    FUN_00408b1c(*(undefined4 *)(param_1 + 0x40 + ((*(byte *)(param_1 + 0x48) ^ 1) & 0x7f) * 4),
                 *(undefined4 *)(param_1 + 0x20));
    local_10 = *local_30;
    local_18 = *(int *)(*(int *)(param_1 + 0x14) + 0x448) *
               ((*(int *)(param_1 + 0x1c) + -1) - local_10) +
               *(int *)(*(int *)(param_1 + 0x14) + 0x44c);
    local_14 = *(int *)(*(int *)(param_1 + 0x14) + 0x450) + *(int *)(param_1 + 0x18) * local_10;
    if (*(int *)(param_1 + 0x20) != 0) {
      while ((local_10 < *(int *)(param_1 + 0x1c) &&
             (iVar3 = FUN_00609a60(param_1,param_3,
                                   *(undefined4 *)
                                    (param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4),param_4,
                                   param_1 + 0x4c,*(int *)(param_1 + 0x20) + 1), iVar3 != 0))) {
        FUN_0060a904(param_1);
        (*local_24)(local_20,local_9,
                    *(int *)(param_1 + 0x40 + (uint)*(byte *)(param_1 + 0x48) * 4) + 1,local_14,
                    local_18);
        *(byte *)(param_1 + 0x48) = *(byte *)(param_1 + 0x48) ^ 1;
        local_10 = local_10 + *piVar4;
        local_18 = local_18 - *(int *)(*(int *)(param_1 + 0x14) + 0x448) * *piVar4;
        local_14 = local_14 + *piVar4 * *(int *)(param_1 + 0x18);
      }
    }
    local_9 = local_9 + '\x01';
    piVar4 = piVar4 + 1;
    local_30 = local_30 + 1;
    local_2c = local_2c + 1;
    local_28 = local_28 + 1;
  } while (local_9 != '\a');
  return;
}

