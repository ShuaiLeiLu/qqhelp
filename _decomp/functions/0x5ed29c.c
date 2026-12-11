// rea decompile_all
// name: FUN_005ed29c
// address: 0x5ed29c
// body: available
// range: 0x5ed29c-0x5ed4d6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005ed29c(int *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  int local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  param_1[2] = param_1[2] + 1;
  *(undefined4 *)(param_2 + 8) = 0;
  *(undefined4 *)(param_2 + 4) = 0;
  *(undefined4 *)(param_2 + 0xc) = 0;
  local_18 = DAT_005ed4d8;
  if (param_1[1] == 0) {
    param_1[1] = param_2;
  }
  else {
    local_28 = 0;
    local_24 = 0;
    local_20 = 0;
    local_1c = 0;
    iVar4 = param_1[1];
    iVar7 = 0;
    do {
      iVar5 = iVar4;
      if (*(int *)(iVar5 + 0xc) != 0) {
        local_1c = local_20;
        local_28 = iVar5;
        local_24 = iVar7;
      }
      uVar1 = *(uint *)(param_2 + 0x10);
      uVar2 = *(uint *)(iVar5 + 0x10);
      if (uVar1 == uVar2) {
        iVar6 = (**(code **)(*param_1 + 4))(param_1,param_2,iVar5);
      }
      else if (uVar2 < uVar1) {
        iVar6 = -1;
      }
      else if (uVar1 < uVar2) {
        iVar6 = 1;
      }
      else {
        iVar6 = 0;
      }
      if (iVar6 == 0) {
        local_14 = *(undefined4 *)(iVar5 + 0x18);
        *(undefined4 *)(iVar5 + 0x18) = *(undefined4 *)(param_2 + 0x18);
        *(undefined4 *)(param_2 + 0x18) = local_14;
        (**(code **)*param_1)(param_1,param_2,0);
        param_1[2] = param_1[2] + -1;
        return iVar5;
      }
      if (iVar6 < 1) {
        iVar4 = *(int *)(iVar5 + 8);
        if (local_20 < 0x20) {
          pbVar3 = (byte *)((int)&local_18 + ((int)local_20 >> 3));
          *pbVar3 = *pbVar3 & ~('\x01' << (local_20 & 7));
        }
      }
      else {
        iVar4 = *(int *)(iVar5 + 4);
        if (local_20 < 0x20) {
          pbVar3 = (byte *)((int)&local_18 + ((int)local_20 >> 3));
          *pbVar3 = *pbVar3 | '\x01' << (local_20 & 7);
        }
      }
      local_20 = local_20 + 1;
      iVar7 = iVar5;
    } while (iVar4 != 0);
    if (iVar6 < 0) {
      *(int *)(iVar5 + 8) = param_2;
    }
    else {
      *(int *)(iVar5 + 4) = param_2;
    }
    local_20 = local_1c;
    if (local_28 == 0) {
      iVar4 = param_1[1];
    }
    else {
      bVar8 = local_1c < 0x1f;
      if (local_1c < 0x20) {
        bVar8 = (*(byte *)((int)&local_18 + ((int)local_1c >> 3)) >> (local_1c & 7) & 1) != 0;
      }
      if (bVar8) {
        iVar4 = 1;
      }
      else {
        iVar4 = -1;
      }
      local_20 = local_1c + 1;
      if (iVar4 < 0) {
        iVar7 = *(int *)(local_28 + 0xc) + -1;
        iVar4 = *(int *)(local_28 + 8);
      }
      else {
        iVar7 = *(int *)(local_28 + 0xc) + 1;
        iVar4 = *(int *)(local_28 + 4);
      }
      if ((iVar7 != -2) && (iVar7 != 2)) {
        *(int *)(local_28 + 0xc) = iVar7;
        local_28 = 0;
      }
    }
    if (iVar4 != 0) {
      while (iVar4 != param_2) {
        bVar8 = local_20 < 0x1f;
        if (local_20 < 0x20) {
          bVar8 = (*(byte *)((int)&local_18 + ((int)local_20 >> 3)) >> (local_20 & 7) & 1) != 0;
        }
        if (bVar8) {
          iVar7 = 1;
        }
        else {
          iVar7 = -1;
        }
        local_20 = local_20 + 1;
        if (iVar7 < 0) {
          *(undefined4 *)(iVar4 + 0xc) = 0xffffffff;
          iVar4 = *(int *)(iVar4 + 8);
        }
        else {
          *(undefined4 *)(iVar4 + 0xc) = 1;
          iVar4 = *(int *)(iVar4 + 4);
        }
      }
    }
    if (local_28 != 0) {
      iVar4 = FUN_005ed17c(param_1,local_28);
      if (local_24 == 0) {
        param_1[1] = iVar4;
      }
      else {
        local_1c = local_1c - 1;
        bVar8 = local_1c < 0x1f;
        if (local_1c < 0x20) {
          bVar8 = (*(byte *)((int)&local_18 + ((int)local_1c >> 3)) >> (local_1c & 7) & 1) != 0;
        }
        if (bVar8) {
          iVar7 = 1;
        }
        else {
          iVar7 = -1;
        }
        if (iVar7 < 0) {
          *(int *)(local_24 + 8) = iVar4;
        }
        else {
          *(int *)(local_24 + 4) = iVar4;
        }
      }
    }
  }
  return param_2;
}

