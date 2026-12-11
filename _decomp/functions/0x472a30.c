// rea decompile_all
// name: FUN_00472a30
// address: 0x472a30
// body: available
// range: 0x472a30-0x472b80 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00472a30(int param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int iStack_20;
  int iStack_1c;
  undefined1 auStack_18 [8];
  
  if (param_2 != (int *)0x0) {
    (**(code **)(*param_2 + 0x44))(param_2,&local_30);
    uVar2 = (uint)*(ushort *)(*(int *)(param_1 + 0x208) + 0x1a);
    local_30 = local_30 - uVar2;
    local_28 = local_28 + uVar2;
    uVar2 = (uint)*(ushort *)(*(int *)(param_1 + 0x20c) + 0x1a);
    local_2c = local_2c - uVar2;
    local_24 = local_24 + uVar2;
    FUN_00459cc8(param_2,&local_30,auStack_18);
    FUN_00459cf4(param_1,auStack_18,&iStack_20);
    local_30 = iStack_20;
    local_2c = iStack_1c;
    FUN_00459cc8(param_2,&local_28,auStack_18);
    FUN_00459cf4(param_1,auStack_18,&iStack_20);
    iVar1 = local_30;
    local_28 = iStack_20;
    local_24 = iStack_1c;
    if (local_30 < 0) {
      FUN_004722a8(*(int *)(param_1 + 0x208),*(int *)(*(int *)(param_1 + 0x208) + 0xc) + local_30);
    }
    else {
      iVar3 = FUN_00459bb4(param_1);
      iVar4 = local_28;
      if (iVar3 < local_28) {
        iVar3 = FUN_00459bb4(param_1);
        if (iVar3 < iVar4 - iVar1) {
          local_28 = FUN_00459bb4(param_1);
          local_28 = local_28 + local_30;
        }
        iVar1 = *(int *)(param_1 + 0x208);
        iVar4 = FUN_00459bb4(param_1);
        FUN_004722a8(iVar1,(*(int *)(iVar1 + 0xc) + local_28) - iVar4);
      }
    }
    iVar1 = local_2c;
    if (local_2c < 0) {
      FUN_004722a8(*(int *)(param_1 + 0x20c),*(int *)(*(int *)(param_1 + 0x20c) + 0xc) + local_2c);
    }
    else {
      iVar3 = FUN_00459bf8(param_1);
      iVar4 = local_24;
      if (iVar3 < local_24) {
        iVar3 = FUN_00459bf8(param_1);
        if (iVar3 < iVar4 - iVar1) {
          local_24 = FUN_00459bf8(param_1);
          local_24 = local_24 + local_2c;
        }
        iVar1 = *(int *)(param_1 + 0x20c);
        iVar4 = FUN_00459bf8(param_1);
        FUN_004722a8(iVar1,(*(int *)(iVar1 + 0xc) + local_24) - iVar4);
      }
    }
  }
  return;
}

