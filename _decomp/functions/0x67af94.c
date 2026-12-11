// rea decompile_all
// name: FUN_0067af94
// address: 0x67af94
// body: available
// range: 0x67af94-0x67b3fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67afb3 (push 0x67b3ff followed by fs-segment stack chaining); handler 0x67b3ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067af94(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 8;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &LAB_0067b3ff;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = 0x67afc4;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67afcc;
  FUN_0040d0a8(uVar2,&local_c);
  local_28 = 0x67afd9;
  FUN_004055a4(&local_c,s__cache_XTLevelUpShelf_0067b418);
  local_28 = 0x67afe4;
  FUN_00405b74(&local_8,local_c);
  local_28 = 0x67aff6;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_8);
  local_28 = 0x67b006;
  (**(code **)(**(int **)(param_1 + 0x5d4) + 0xcc))(*(int **)(param_1 + 0x5d4),uVar2);
  local_28 = 0x67b014;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67b01c;
  FUN_0040d0a8(uVar2,(int)register0x00000010 + -0x14);
  local_28 = 0x67b029;
  FUN_004055a4((int)register0x00000010 + -0x14,s__cache_XTLevelUpQuality_0067b438);
  local_28 = 0x67b034;
  FUN_00405b74((int)register0x00000010 + -0x10,unaff_ESI);
  local_28 = 0x67b046;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EBX);
  local_28 = 0x67b056;
  (**(code **)(**(int **)(param_1 + 0x5d8) + 0xcc))(*(int **)(param_1 + 0x5d8),uVar2);
  local_28 = 0x67b064;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67b06c;
  FUN_0040d0a8(uVar2,&local_1c);
  local_28 = 0x67b079;
  FUN_004055a4(&local_1c,s__cache_XTAutoAD_0067b458);
  local_28 = 0x67b084;
  FUN_00405b74((int)register0x00000010 + -0x18,local_1c);
  local_28 = 0x67b096;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_EDI);
  local_28 = 0x67b0a6;
  (**(code **)(**(int **)(param_1 + 0x5e4) + 0xcc))(*(int **)(param_1 + 0x5e4),uVar2);
  local_28 = 0x67b0b4;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67b0bc;
  FUN_0040d0a8(uVar2,&local_24);
  local_28 = 0x67b0c9;
  FUN_004055a4(&local_24,s__cache_XTSaleEdt_0067b470);
  local_28 = 0x67b0d4;
  FUN_00405b74(&local_20,local_24);
  local_28 = 0x67b0e6;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_20);
  local_28 = 0x67b0f6;
  (**(code **)(**(int **)(param_1 + 0x5dc) + 0xd0))(*(int **)(param_1 + 0x5dc),uVar2);
  local_28 = 0x67b104;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67b10c;
  FUN_0040d0a8(uVar2,&local_2c);
  local_28 = 0x67b119;
  FUN_004055a4(&local_2c,s__cache_XTMoneyEdt_0067b48c);
  local_28 = 0x67b124;
  FUN_00405b74(&local_28,local_2c);
  iVar4 = local_28;
  local_28 = 0x67b136;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),iVar4);
  local_28 = 0x67b146;
  (**(code **)(**(int **)(param_1 + 0x5e0) + 0xd0))(*(int **)(param_1 + 0x5e0),uVar2);
  local_28 = 0x67b154;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
  local_28 = 0x67b15c;
  FUN_0040d0a8(uVar2,&local_34);
  local_28 = 0x67b169;
  FUN_004055a4(&local_34,s__cache_XTSaleMoney_0067b4a8);
  local_28 = 0x67b174;
  FUN_00405b74(&local_30,local_34);
  local_28 = 0x67b186;
  uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_30);
  local_28 = 0x67b196;
  (**(code **)(**(int **)(param_1 + 0x5e8) + 0xcc))(*(int **)(param_1 + 0x5e8),uVar2);
  local_28 = 0x67b1a1;
  iVar4 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x5c8));
  if (iVar4 != 0) {
    local_28 = 0x67b1b0;
    uVar2 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x5c8));
    local_28 = 0x67b1b7;
    FUN_00495f98(uVar2,0);
    local_28 = 0x67b1c2;
    uVar2 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x5c8));
    local_28 = 0x67b1ce;
    FUN_004960e0(uVar2,3,0);
  }
  local_28 = 0x67b1df;
  iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c));
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    do {
      local_28 = 0x67b1fb;
      uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
      local_28 = 0x67b203;
      FUN_0040d0a8(uVar2,&local_3c);
      local_28 = 0x67b210;
      FUN_004055a4(&local_3c,s__cache_CropID_0067b4c4);
      local_28 = 0x67b21b;
      FUN_00405b74(&local_38,local_3c);
      local_28 = 0x67b22d;
      iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_38);
      if (extraout_EDX == 0) {
        if (iVar3 != 0) {
LAB_0067b243:
          local_28 = 0x67b251;
          uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
          local_28 = 0x67b259;
          FUN_0040d0a8(uVar2,&local_44);
          local_28 = 0x67b266;
          FUN_004055a4(&local_44,s__cache_CropID_0067b4c4);
          local_28 = 0x67b271;
          FUN_00405b74(&local_40,local_44);
          local_28 = 0x67b283;
          local_2c = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                               (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_40);
          local_30 = 0x67b298;
          local_28 = extraout_EDX_00;
          iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar5);
          if (*(int *)**(undefined4 **)(iVar3 + 0xc) >> 0x1f == local_28 &&
              *(int *)**(undefined4 **)(iVar3 + 0xc) == local_2c) {
            local_28 = 0x67b2c0;
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar5);
            local_28 = 0x67b2cc;
            FUN_004960e0(uVar2,3,1);
            local_28 = 0x67b2d9;
            FUN_00556a24(*(undefined4 *)(param_1 + 0x5c8),iVar5);
            local_28 = 0x67b2ec;
            uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x5c8) + 0x22c),iVar5);
            local_28 = 0x67b2f6;
            FUN_00495f98(uVar2,&LAB_0067b4dc);
            break;
          }
        }
      }
      else if (0 < extraout_EDX) goto LAB_0067b243;
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  local_28 = 0x67b311;
  iVar4 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c));
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    do {
      local_28 = 0x67b32e;
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar5);
      local_28 = *(int *)**(undefined4 **)(iVar3 + 0xc);
      local_2c = 0x67b344;
      uVar2 = (**(code **)(**(int **)(param_1 + 0x5cc) + 0xcc))();
      iVar3 = local_28;
      local_28 = 0x67b353;
      local_28 = FUN_00722414(*(undefined4 *)PTR_DAT_0078692c,uVar2,iVar3);
      local_2c = 0x67b367;
      uVar2 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x648) + 0x22c),iVar5);
      iVar3 = local_28;
      local_28 = 0x67b36d;
      FUN_00495f30(uVar2,iVar3);
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0067b409;
  local_20 = (undefined1 *)0x67b386;
  FUN_004052dc(&local_44,local_24,puVar1);
  local_20 = (undefined1 *)0x67b38e;
  FUN_004059e8(&local_40);
  local_20 = (undefined1 *)0x67b396;
  FUN_004052dc(&local_3c);
  local_20 = (undefined1 *)0x67b39e;
  FUN_004059e8(&local_38);
  local_20 = (undefined1 *)0x67b3a6;
  FUN_004052dc(&local_34);
  local_20 = (undefined1 *)0x67b3ae;
  FUN_004059e8(&local_30);
  local_20 = (undefined1 *)0x67b3b6;
  FUN_004052dc(&local_2c);
  local_20 = (undefined1 *)0x67b3be;
  FUN_004059e8(&local_28);
  local_20 = (undefined1 *)0x67b3c6;
  FUN_004052dc(&local_24);
  local_20 = (undefined1 *)0x67b3ce;
  FUN_004059e8(&local_20);
  local_20 = (undefined1 *)0x67b3d6;
  FUN_004052dc(&local_1c);
  local_20 = (undefined1 *)0x67b3de;
  FUN_004059e8((int)register0x00000010 + -0x18);
  local_20 = (undefined1 *)0x67b3e6;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_20 = (undefined1 *)0x67b3ee;
  FUN_004059e8((int)register0x00000010 + -0x10);
  local_20 = (undefined1 *)0x67b3f6;
  FUN_004052dc(&local_c);
  local_20 = (undefined1 *)0x67b3fe;
  FUN_004059e8(&local_8);
  return;
}

