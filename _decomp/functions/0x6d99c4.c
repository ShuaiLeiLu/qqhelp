// rea decompile_all
// name: FUN_006d99c4
// address: 0x6d99c4
// body: available
// range: 0x6d99c4-0x6d9e13 inclusive
// range: 0x6d9e1e-0x6d9e40 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d99e3 (push 0x6d9e41 followed by fs-segment stack chaining); handler 0x6d9e41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d99f1 (push 0x6d9e14 followed by fs-segment stack chaining); handler 0x6d9e14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006d99c4(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 fVar7;
  undefined4 local_3c;
  int local_38;
  undefined2 local_34;
  undefined2 uStack_32;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  local_1c = local_8 + 4;
  local_28 = local_8 + 4;
  iVar6 = 7;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = &LAB_006d9e41;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_006d9e14;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = 0x99fb;
  uStack_32 = 0x6d;
  uVar2 = FUN_0058f038(param_2);
  local_34 = 0x9a05;
  uStack_32 = 0x6d;
  piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
  local_34 = 0x9a0a;
  uStack_32 = 0x6d;
  local_c = (**(code **)(*piVar3 + 0x34))();
  if (-1 < local_c + -1) {
    iVar6 = 0;
    do {
      local_34 = 0x9a20;
      uStack_32 = 0x6d;
      uVar2 = FUN_0058f038(param_2);
      local_34 = 0x9a2a;
      uStack_32 = 0x6d;
      piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
      local_34 = 0x9a31;
      uStack_32 = 0x6d;
      uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
      local_34 = 0x9a3b;
      uStack_32 = 0x6d;
      piVar3 = (int *)FUN_00589434(uVar2,&DAT_006d9e70);
      local_34 = 0x9a43;
      uStack_32 = 0x6d;
      uVar2 = (**(code **)(*piVar3 + 0x100))();
      local_34 = 0x9a53;
      uStack_32 = 0x6d;
      iVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar2);
      if (iVar4 != 0) {
        local_34 = 0x9a67;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9a71;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9a78;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9a85;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,&DAT_006d9e7c,local_8 + -8);
        local_34 = 0x9a8f;
        uStack_32 = 0x6d;
        iVar5 = FUN_0040d250(unaff_EBX,0);
        if (iVar5 == 1) {
          *(undefined1 *)(iVar4 + 0x7d) = 1;
        }
        local_34 = 0x9aa0;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9aaa;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9ab1;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9abe;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_g_opt_006d9e8c,local_8 + -0xc);
        local_34 = 0x9ac8;
        uStack_32 = 0x6d;
        iVar5 = FUN_0040d250(unaff_ESI,0);
        if (iVar5 == 1) {
          *(undefined1 *)(iVar4 + 0x7f) = 1;
        }
        local_34 = 0x9ad9;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9ae3;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9aea;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9af7;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_score_006d9e9c,local_8 + -0x10);
        local_34 = 0x9b01;
        uStack_32 = 0x6d;
        iVar5 = FUN_0040d250(unaff_EDI,0);
        *(int *)(iVar4 + 0x150) = iVar5;
        if (iVar5 == 0) {
          *(undefined4 *)(iVar4 + 0x150) = 0x1e;
        }
        local_34 = 0x9b24;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9b2e;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9b35;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9b42;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_price_006d9eac,&local_1c);
        local_34 = 0x9b4c;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_1c,0);
        *(undefined4 *)(iVar4 + 0x28) = uVar2;
        local_34 = 0x9b59;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9b63;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9b6a;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9b77;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,&PTR_LAB_006d9ebc,&local_20);
        local_34 = 0x9b81;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_20,0);
        *(undefined4 *)(iVar4 + 0x60) = uVar2;
        local_34 = 0x9b8e;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9b98;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9b9f;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9bac;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_coupon_price_006d9ec8,&local_24);
        local_34 = 0x9bb6;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_24,0);
        *(undefined4 *)(iVar4 + 0x2c) = uVar2;
        local_34 = 0x9bc3;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9bcd;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9bd4;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9be1;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_parent_id_006d9ee0,&local_28);
        local_34 = 0x9beb;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_28,0);
        *(undefined4 *)(iVar4 + 0x68) = uVar2;
        local_34 = 0x9bf8;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9c02;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9c09;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9c16;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,&DAT_006d9ef4,&local_2c);
        local_34 = 0x9c20;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_2c,0);
        *(undefined4 *)(iVar4 + 100) = uVar2;
        if (*(int *)(iVar4 + 0x2c) < 1) {
          *(undefined1 *)(iVar4 + 0x154) = 0;
        }
        else {
          *(undefined1 *)(iVar4 + 0x154) = 1;
          local_34 = 0x9c4f;
          uStack_32 = 0x6d;
          FUN_004055e8(iVar4 + 0x10,&DAT_006d9f04,*(undefined4 *)(iVar4 + 0x10));
          *(undefined4 *)(iVar4 + 0x28) = *(undefined4 *)(iVar4 + 0x2c);
        }
        local_34 = 0x9c6e;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9c78;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9c7f;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9c8c;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,s_output_006d9f14,&local_30);
        local_34 = 0x9c96;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_30,0);
        *(undefined4 *)(iVar4 + 0x5c) = uVar2;
        local_34 = 0x9ca3;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9cad;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9cb4;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9cc1;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,&DAT_006d9f24,&local_34);
        uVar2 = CONCAT22(uStack_32,local_34);
        local_34 = 0x9ccb;
        uStack_32 = 0x6d;
        iVar5 = FUN_0040d250(uVar2,0);
        *(int *)(iVar4 + 0x50) = iVar5;
        fVar7 = ((float10)(iVar5 * 0x32) / (float10)_DAT_006d9f2c) * (float10)_DAT_006d9f30;
        local_3c = SUB104(fVar7,0);
        local_38 = (int)((unkuint10)fVar7 >> 0x20);
        local_34 = (undefined2)((unkuint10)fVar7 >> 0x40);
        iVar5 = FUN_0043d9d8();
        *(double *)(iVar4 + 0x30) = (double)((float)iVar5 / _DAT_006d9f30);
        fVar7 = _DAT_006d9f34 * ((float10)(*(int *)(iVar4 + 0x50) * 0x32) / (float10)_DAT_006d9f2c)
                * (float10)_DAT_006d9f30;
        local_3c = SUB104(fVar7,0);
        local_38 = (int)((unkuint10)fVar7 >> 0x20);
        local_34 = (undefined2)((unkuint10)fVar7 >> 0x40);
        iVar5 = FUN_0043d9d8();
        *(double *)(iVar4 + 0x38) = (double)((float)iVar5 / _DAT_006d9f30);
        fVar7 = ((float10)(*(int *)(iVar4 + 0x50) * 0x32) / (float10)_DAT_006d9f2c) *
                (float10)_DAT_006d9f40 * (float10)_DAT_006d9f30;
        local_3c = SUB104(fVar7,0);
        local_38 = (int)((unkuint10)fVar7 >> 0x20);
        local_34 = (undefined2)((unkuint10)fVar7 >> 0x40);
        iVar5 = FUN_0043d9d8();
        *(double *)(iVar4 + 0x40) = (double)((float)iVar5 / _DAT_006d9f30);
        fVar7 = _DAT_006d9f34 *
                ((float10)(*(int *)(iVar4 + 0x50) * 0x32) / (float10)_DAT_006d9f2c) *
                (float10)_DAT_006d9f40 * (float10)_DAT_006d9f30;
        local_3c = SUB104(fVar7,0);
        local_38 = (int)((unkuint10)fVar7 >> 0x20);
        local_34 = (undefined2)((unkuint10)fVar7 >> 0x40);
        local_38 = FUN_0043d9d8();
        *(double *)(iVar4 + 0x48) = (double)((float)local_38 / _DAT_006d9f30);
        local_34 = 0x9dd2;
        uStack_32 = 0x6d;
        uVar2 = FUN_0058f038(param_2);
        local_34 = 0x9ddc;
        uStack_32 = 0x6d;
        piVar3 = (int *)FUN_00589780(uVar2,s_cropsParames_006d9e58);
        local_34 = 0x9de3;
        uStack_32 = 0x6d;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar6);
        local_34 = 0x9df0;
        uStack_32 = 0x6d;
        FUN_00589548(uVar2,&PTR_LAB_006d9ebc,&local_3c);
        local_34 = 0x9dfa;
        uStack_32 = 0x6d;
        uVar2 = FUN_0040d250(local_3c,0);
        *(undefined4 *)(iVar4 + 0x60) = uVar2;
      }
      iVar6 = iVar6 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006d9e48;
  local_20 = (undefined1 *)0x6d9e33;
  FUN_004052dc(&local_3c,local_24,puVar1);
  local_20 = (undefined1 *)0x6d9e40;
  FUN_00405300(&local_34,10);
  return;
}

