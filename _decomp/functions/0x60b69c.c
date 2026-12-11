// rea decompile_all
// name: FUN_0060b69c
// address: 0x60b69c
// body: available
// range: 0x60b69c-0x60b6cc inclusive
// range: 0x60b6e9-0x60b8f0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060b69c(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  longlong lVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  char local_34;
  byte abStack_33 [3];
  int local_30;
  int local_2c;
  int local_28;
  code *local_20;
  int local_1c;
  int *local_18;
  int *local_14;
  
  local_20 = (code *)0x0;
  local_1c = 0;
  iVar5 = *(int *)(param_1 + 0x14);
  switch(*(undefined1 *)(iVar5 + 0x45d)) {
  case 0:
  case 3:
    cVar1 = *(char *)(iVar5 + 0x45c);
    if (((cVar1 == '\x01') || (cVar1 == '\x04')) || (cVar1 == '\b')) {
      local_20 = (code *)&LAB_0060b3b4;
      local_1c = param_1;
    }
    else if (cVar1 == '\x10') {
      local_20 = FUN_0060b480;
      local_1c = param_1;
    }
    break;
  case 2:
    if (*(char *)(iVar5 + 0x45c) == '\b') {
      local_20 = FUN_0060b2b8;
      local_1c = param_1;
    }
    else if (*(char *)(iVar5 + 0x45c) == '\x10') {
      local_20 = (code *)&LAB_0060b330;
      local_1c = param_1;
    }
    break;
  case 4:
    if (*(char *)(iVar5 + 0x45c) == '\b') {
      local_20 = FUN_0060b5dc;
      local_1c = param_1;
    }
    else if (*(char *)(iVar5 + 0x45c) == '\x10') {
      local_20 = (code *)&LAB_0060b634;
      local_1c = param_1;
    }
    break;
  case 6:
    if (*(char *)(iVar5 + 0x45c) == '\b') {
      local_20 = FUN_0060b4cc;
      local_1c = param_1;
    }
    else if (*(char *)(iVar5 + 0x45c) == '\x10') {
      local_20 = FUN_0060b554;
      local_1c = param_1;
    }
  }
  local_34 = '\0';
  local_18 = &DAT_00785408;
  piVar7 = &DAT_00785440;
  local_14 = &DAT_007853ec;
  piVar6 = &DAT_00785424;
  do {
    iVar5 = *piVar7;
    iVar3 = (*(int *)(param_1 + 0x18) - *local_18) + iVar5 + -1;
    uVar4 = FUN_00608358(iVar3 / iVar5,
                         CONCAT31((int3)((uint)(iVar3 % iVar5) >> 8),
                                  *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x45d)),
                         CONCAT31((int3)((uint)iVar5 >> 8),
                                  *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x45c)));
    *(undefined4 *)(param_1 + 0x20) = uVar4;
    FUN_00408b1c(*(undefined4 *)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x20));
    local_30 = *local_14;
    local_28 = *(int *)(*(int *)(param_1 + 0x14) + 0x448) *
               ((*(int *)(param_1 + 0x1c) + -1) - local_30) +
               *(int *)(*(int *)(param_1 + 0x14) + 0x44c);
    iVar5 = *(int *)(param_1 + 0x18) * local_30;
    local_2c = *(int *)(*(int *)(param_1 + 0x14) + 0x450) + iVar5;
    if (*(int *)(param_1 + 0x20) != 0) {
      for (; local_30 < *(int *)(param_1 + 0x1c); local_30 = local_30 + *piVar6) {
        (*local_20)(local_1c,CONCAT31((int3)((uint)iVar5 >> 8),local_34),local_28,local_2c,
                    *(undefined4 *)(param_1 + 0x3c));
        abStack_33[0] = FUN_0060b8f4(param_1);
        FUN_0060ae70(param_1,param_3,abStack_33,1);
        FUN_0060ae70(param_1,param_3,*(undefined4 *)(param_1 + 0x28 + (uint)abStack_33[0] * 4),
                     *(undefined4 *)(param_1 + 0x20));
        local_28 = local_28 - *(int *)(*(int *)(param_1 + 0x14) + 0x448) * *piVar6;
        lVar2 = (longlong)*piVar6 * (longlong)*(int *)(param_1 + 0x18);
        iVar5 = (int)((ulonglong)lVar2 >> 0x20);
        local_2c = local_2c + (int)lVar2;
      }
    }
    local_34 = local_34 + '\x01';
    piVar6 = piVar6 + 1;
    local_14 = local_14 + 1;
    piVar7 = piVar7 + 1;
    local_18 = local_18 + 1;
  } while (local_34 != '\a');
  FUN_0060aec4(param_1,param_3);
  return;
}

