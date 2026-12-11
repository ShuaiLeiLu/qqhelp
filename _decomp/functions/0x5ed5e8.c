// rea decompile_all
// name: FUN_005ed5e8
// address: 0x5ed5e8
// body: available
// range: 0x5ed5e8-0x5ed8e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ed5e8(int *param_1,undefined4 param_2,undefined4 param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  undefined4 local_30;
  int local_2c;
  int iStack_28;
  int iStack_24;
  int local_20;
  uint uStack_1c;
  int iStack_18;
  uint local_14;
  
  local_14 = FUN_005edbdc(PTR_PTR_005e4d70,param_2);
  local_20 = 0;
  local_30 = DAT_005ed8e8;
  uVar7 = 0;
  iVar2 = param_1[1];
  local_2c = 0;
  while( true ) {
    if (iVar2 == 0) {
      return;
    }
    if (*(uint *)(iVar2 + 0x10) < local_14) {
      iVar4 = -1;
    }
    else if (local_14 < *(uint *)(iVar2 + 0x10)) {
      iVar4 = 1;
    }
    else {
      iVar4 = 0;
    }
    if (iVar4 == 0) {
      iVar4 = (**(code **)(*param_1 + 8))(param_1,param_2,iVar2);
    }
    iVar5 = (int)uVar7 >> 3;
    if (iVar4 == 0) break;
    local_2c = iVar2;
    if (iVar4 < 1) {
      iVar2 = *(int *)(iVar2 + 8);
      if (uVar7 < 0x20) {
        *(byte *)((int)&local_30 + iVar5) =
             *(byte *)((int)&local_30 + iVar5) & ~('\x01' << (uVar7 & 7));
      }
    }
    else {
      iVar2 = *(int *)(iVar2 + 4);
      if (uVar7 < 0x20) {
        *(byte *)((int)&local_30 + iVar5) =
             *(byte *)((int)&local_30 + iVar5) | '\x01' << (uVar7 & 7);
      }
    }
    uVar7 = uVar7 + 1;
    local_20 = iVar4;
  }
  iStack_28 = iVar2;
  iStack_24 = local_2c;
  if (*(int *)(iVar2 + 0xc) < 0) {
    iVar4 = *(int *)(iVar2 + 8);
    if (uVar7 < 0x20) {
      *(byte *)((int)&local_30 + iVar5) =
           *(byte *)((int)&local_30 + iVar5) & ~('\x01' << (uVar7 & 7));
    }
    iVar5 = -1;
  }
  else {
    iVar4 = *(int *)(iVar2 + 4);
    if (uVar7 < 0x20) {
      *(byte *)((int)&local_30 + iVar5) = *(byte *)((int)&local_30 + iVar5) | '\x01' << (uVar7 & 7);
    }
    iVar5 = 1;
  }
  iVar3 = 0;
  if (iVar4 != 0) {
    iVar6 = -iVar5;
    iVar3 = iVar2;
    uVar8 = uVar7;
    do {
      iVar2 = iVar4;
      uVar8 = uVar8 + 1;
      local_2c = iVar3;
      if (iVar6 < 0) {
        iVar4 = *(int *)(iVar2 + 8);
        if (uVar8 < 0x20) {
          pbVar1 = (byte *)((int)&local_30 + ((int)uVar8 >> 3));
          *pbVar1 = *pbVar1 & ~('\x01' << (uVar8 & 7));
        }
      }
      else {
        iVar4 = *(int *)(iVar2 + 4);
        if (uVar8 < 0x20) {
          pbVar1 = (byte *)((int)&local_30 + ((int)uVar8 >> 3));
          *pbVar1 = *pbVar1 | '\x01' << (uVar8 & 7);
        }
      }
      iVar3 = iVar2;
    } while (iVar4 != 0);
    if (local_2c == iStack_28) {
      local_20 = iVar5;
    }
    else {
      local_20 = iVar6;
    }
    if (iVar6 < 1) {
      iVar3 = *(int *)(iVar2 + 4);
    }
    else {
      iVar3 = *(int *)(iVar2 + 8);
    }
  }
  if (local_2c == 0) {
    param_1[1] = iVar3;
  }
  else if (local_20 < 0) {
    *(int *)(local_2c + 8) = iVar3;
  }
  else {
    *(int *)(local_2c + 4) = iVar3;
  }
  if (local_2c == iStack_28) {
    iVar4 = iVar2;
  }
  else {
    iVar4 = local_2c;
  }
  if (iVar2 != iStack_28) {
    *(undefined4 *)(iVar2 + 8) = *(undefined4 *)(iStack_28 + 8);
    *(undefined4 *)(iVar2 + 4) = *(undefined4 *)(iStack_28 + 4);
    *(undefined4 *)(iVar2 + 0xc) = *(undefined4 *)(iStack_28 + 0xc);
    if (iStack_24 == 0) {
      param_1[1] = iVar2;
    }
    else {
      uVar7 = uVar7 - 1;
      bVar9 = uVar7 < 0x1f;
      if (uVar7 < 0x20) {
        bVar9 = (*(byte *)((int)&local_30 + ((int)uVar7 >> 3)) >> (uVar7 & 7) & 1) != 0;
      }
      if (bVar9) {
        *(int *)(iStack_24 + 4) = iVar2;
      }
      else {
        *(int *)(iStack_24 + 8) = iVar2;
      }
    }
  }
  if (iVar4 != 0) {
    local_2c = 0;
    uVar7 = 0;
    iVar2 = param_1[1];
    while (iVar4 != iVar2) {
      bVar9 = uVar7 < 0x1f;
      if (uVar7 < 0x20) {
        bVar9 = (*(byte *)((int)&local_30 + ((int)uVar7 >> 3)) >> (uVar7 & 7) & 1) != 0;
      }
      if (bVar9) {
        iVar5 = *(int *)(iVar2 + 4);
        *(int *)(iVar2 + 4) = local_2c;
      }
      else {
        iVar5 = *(int *)(iVar2 + 8);
        *(int *)(iVar2 + 8) = local_2c;
      }
      uVar7 = uVar7 + 1;
      local_2c = iVar2;
      iVar2 = iVar5;
    }
    uStack_1c = 1;
    iVar4 = local_20;
    while( true ) {
      if (uStack_1c != 0) {
        if (iVar4 < 0) {
          iStack_18 = *(int *)(iVar2 + 0xc) + 1;
        }
        else {
          iStack_18 = *(int *)(iVar2 + 0xc) + -1;
        }
        if ((iStack_18 == -2) || (iStack_18 == 2)) {
          iVar2 = FUN_005ed17c(param_1,iVar2);
          iStack_18 = *(int *)(iVar2 + 0xc);
        }
        else {
          *(int *)(iVar2 + 0xc) = iStack_18;
        }
        uStack_1c = (uint)(iStack_18 == 0);
      }
      iVar5 = local_2c;
      if (local_2c == 0) break;
      uVar7 = uVar7 - 1;
      bVar9 = uVar7 < 0x1f;
      if (uVar7 < 0x20) {
        bVar9 = (*(byte *)((int)&local_30 + ((int)uVar7 >> 3)) >> (uVar7 & 7) & 1) != 0;
      }
      if (bVar9) {
        iVar4 = 1;
      }
      else {
        iVar4 = -1;
      }
      if (iVar4 < 0) {
        local_2c = *(int *)(local_2c + 8);
        *(int *)(iVar5 + 8) = iVar2;
        iVar2 = iVar5;
      }
      else {
        local_2c = *(int *)(local_2c + 4);
        *(int *)(iVar5 + 4) = iVar2;
        iVar2 = iVar5;
      }
    }
    param_1[1] = iVar2;
  }
  if (iStack_28 != 0) {
    FUN_005edbc8(iStack_28,param_3);
    (**(code **)*param_1)(param_1,iStack_28,0);
    param_1[2] = param_1[2] + -1;
  }
  return;
}

