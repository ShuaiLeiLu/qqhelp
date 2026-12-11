// rea decompile_all
// name: FUN_00471f30
// address: 0x471f30
// body: available
// range: 0x471f30-0x472109 inclusive
// range: 0x472227-0x47222d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00471f30(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int local_18;
  int local_14;
  int local_10;
  undefined1 local_c [8];
  
  puVar5 = local_c + 8;
  puVar6 = local_c + 8;
  if ((*(char *)(param_1 + 0x1f) == '\0') || (3 < *(ushort *)(param_2 + 4))) {
    switch(*(undefined2 *)(param_2 + 4)) {
    case 0:
      FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - (uint)*(ushort *)(param_1 + 8));
      break;
    case 1:
      FUN_004722a8(param_1,*(int *)(param_1 + 0xc) + (uint)*(ushort *)(param_1 + 8));
      break;
    case 2:
      iVar4 = FUN_00471e38(param_1,1,0);
      FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - iVar4);
      break;
    case 3:
      iVar4 = FUN_00471e38(param_1,1,0);
      FUN_004722a8(param_1,iVar4 + *(int *)(param_1 + 0xc));
      break;
    case 4:
      if (*(int *)(param_1 + 0x14) < 0x8000) {
        FUN_004722a8(param_1,(int)*(short *)(param_2 + 6));
      }
      else {
        uVar3 = func_0x00471ed0();
        FUN_004722a8(param_1,uVar3,puVar5);
      }
      break;
    case 5:
      if (*(char *)(param_1 + 0x1d) != '\0') {
        if (*(int *)(param_1 + 0x14) < 0x8000) {
          FUN_004722a8(param_1,(int)*(short *)(param_2 + 6));
        }
        else {
          uVar3 = func_0x00471ed0();
          FUN_004722a8(param_1,uVar3,puVar6);
        }
      }
      break;
    case 6:
      FUN_004722a8(param_1,0);
      break;
    case 7:
      FUN_004722a8(param_1,*(undefined4 *)(param_1 + 0x14));
    }
  }
  else {
    if (*(ushort *)(param_2 + 4) < 2) {
      iVar4 = *(int *)(param_1 + 0x40);
      local_10 = (int)((longlong)(ulonglong)(uint)*(ushort *)(param_1 + 8) / (longlong)iVar4);
      local_14 = (int)((longlong)(ulonglong)(uint)*(ushort *)(param_1 + 8) % (longlong)iVar4);
    }
    else if ((ushort)(*(ushort *)(param_2 + 4) - 2) < 2) {
      iVar4 = *(int *)(param_1 + 0x3c);
      local_14 = (int)(uint)*(ushort *)(param_1 + 10) % iVar4;
      local_10 = (int)(uint)*(ushort *)(param_1 + 10) / iVar4;
    }
    else {
      iVar4 = 0;
      local_10 = 0;
      local_14 = 0;
    }
    local_18 = 0;
    for (; 0 < iVar4; iVar4 = iVar4 + -1) {
      iVar2 = FUN_00408b0c();
      if (iVar2 - local_18 < *(int *)(param_1 + 0x20)) {
        Sleep(*(int *)(param_1 + 0x20) - (iVar2 - local_18));
      }
      sVar1 = *(short *)(param_2 + 4);
      if (sVar1 == 0) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - local_10);
      }
      else if (sVar1 == 1) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) + local_10);
      }
      else if (sVar1 == 2) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - local_10);
      }
      else if (sVar1 == 3) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) + local_10);
      }
      (**(code **)(**(int **)(param_1 + 4) + 0x88))();
      local_18 = iVar2;
    }
    if (0 < local_14) {
      sVar1 = *(short *)(param_2 + 4);
      if (sVar1 == 0) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - local_14);
      }
      else if (sVar1 == 1) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) + local_14);
      }
      else if (sVar1 == 2) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) - local_14);
      }
      else if (sVar1 == 3) {
        FUN_004722a8(param_1,*(int *)(param_1 + 0xc) + local_14);
      }
    }
  }
  return;
}

