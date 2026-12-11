// rea decompile_all
// name: FUN_005fa050
// address: 0x5fa050
// body: available
// range: 0x5fa050-0x5fa349 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005fa050(int *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  uint uVar8;
  undefined4 *local_24;
  uint local_20;
  uint local_1c;
  uint uStack_14;
  
  iVar2 = param_1[0x6e];
  local_24 = *(undefined4 **)(iVar2 + 0xa4);
  local_1c = 0;
  puVar3 = (undefined4 *)param_1[6];
  puVar7 = (undefined1 *)*puVar3;
  iVar4 = puVar3[1];
  if (local_24 == (undefined4 *)0x0) {
    if (iVar4 == 0) {
      iVar4 = (*(code *)puVar3[3])(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      iVar4 = puVar3[1];
      puVar7 = (undefined1 *)*puVar3;
    }
    iVar4 = iVar4 + -1;
    uVar1 = *puVar7;
    puVar6 = puVar7 + 1;
    if (iVar4 == 0) {
      iVar4 = (*(code *)puVar3[3])(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      iVar4 = puVar3[1];
      puVar6 = (undefined1 *)*puVar3;
    }
    iVar4 = iVar4 + -1;
    puVar7 = puVar6 + 1;
    local_1c = CONCAT11(uVar1,*puVar6) - 2;
    if ((int)local_1c < 0) {
      local_20 = 0;
      uVar8 = 0;
      puVar5 = (undefined4 *)0x0;
    }
    else {
      if (param_1[0x68] == 0xfe) {
        uStack_14 = *(uint *)(iVar2 + 0x60);
      }
      else {
        uStack_14 = *(uint *)(iVar2 + -0x31c + param_1[0x68] * 4);
      }
      if (local_1c < uStack_14) {
        uStack_14 = local_1c;
      }
      local_24 = (undefined4 *)(**(code **)(param_1[1] + 4))(param_1,1,uStack_14 + 0x14);
      *local_24 = 0;
      *(char *)(local_24 + 1) = (char)param_1[0x68];
      local_24[2] = local_1c;
      local_24[3] = uStack_14;
      puVar5 = local_24 + 5;
      local_24[4] = puVar5;
      *(undefined4 **)(iVar2 + 0xa4) = local_24;
      uVar8 = 0;
      *(undefined4 *)(iVar2 + 0xa8) = 0;
      local_20 = uStack_14;
    }
  }
  else {
    uVar8 = *(uint *)(iVar2 + 0xa8);
    local_20 = local_24[3];
    puVar5 = (undefined4 *)(local_24[4] + uVar8);
  }
  do {
    if (local_20 <= uVar8) {
      if (local_24 != (undefined4 *)0x0) {
        if (param_1[0x4c] == 0) {
          param_1[0x4c] = (int)local_24;
        }
        else {
          puVar5 = (undefined4 *)param_1[0x4c];
          while ((undefined4 *)*puVar5 != (undefined4 *)0x0) {
            puVar5 = (undefined4 *)*puVar5;
          }
          *puVar5 = local_24;
        }
        puVar5 = (undefined4 *)local_24[4];
        local_1c = local_24[2] - local_20;
      }
      *(undefined4 *)(iVar2 + 0xa4) = 0;
      if (param_1[0x68] == 0xe0) {
        FUN_005f9ba0(param_1,puVar5,local_20,local_1c);
      }
      else if (param_1[0x68] == 0xee) {
        FUN_005f9e04(param_1,puVar5,local_20,local_1c);
      }
      else {
        iVar2 = *param_1;
        *(undefined4 *)(iVar2 + 0x14) = 0x5b;
        *(int *)(iVar2 + 0x18) = param_1[0x68];
        *(uint *)(iVar2 + 0x1c) = local_20 + local_1c;
        (**(code **)(*param_1 + 4))(param_1,1);
      }
      *puVar3 = puVar7;
      puVar3[1] = iVar4;
      if (0 < (int)local_1c) {
        (**(code **)(param_1[6] + 0x10))(param_1,local_1c);
      }
      return 1;
    }
    *puVar3 = puVar7;
    puVar3[1] = iVar4;
    *(uint *)(iVar2 + 0xa8) = uVar8;
    if (iVar4 == 0) {
      iVar4 = (*(code *)puVar3[3])(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      iVar4 = puVar3[1];
      puVar7 = (undefined1 *)*puVar3;
    }
    for (; (uVar8 < local_20 && (iVar4 != 0)); iVar4 = iVar4 + -1) {
      uVar1 = *puVar7;
      puVar7 = puVar7 + 1;
      *(undefined1 *)puVar5 = uVar1;
      puVar5 = (undefined4 *)((int)puVar5 + 1);
      uVar8 = uVar8 + 1;
    }
  } while( true );
}

