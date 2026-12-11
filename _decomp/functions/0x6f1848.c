// rea decompile_all
// name: FUN_006f1848
// address: 0x6f1848
// body: available
// range: 0x6f1848-0x6f1a0e inclusive
// range: 0x6f1a21-0x6f1ad3 inclusive
// range: 0x6f1ade-0x6f1b50 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1876 (push 0x6f1b51 followed by fs-segment stack chaining); handler 0x6f1b51 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1884 (push 0x6f1ad4 followed by fs-segment stack chaining); handler 0x6f1ad4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f19b4 (push 0x6f1a0f followed by fs-segment stack chaining); handler 0x6f1a0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006f1948) */

void FUN_006f1848(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined *local_68;
  undefined4 local_64;
  undefined1 *puStack_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined4 local_50;
  undefined *puStack_4c;
  undefined4 uStack_48;
  undefined *puStack_44;
  undefined1 *puStack_40;
  undefined *puStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x10;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  uStack_1c = (undefined1 *)0x6f186b;
  local_8 = param_1;
  FUN_00405e38(&local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_006f1b51;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_006f1ad4;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (local_8 == DAT_0078dc08) {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    uStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    goto LAB_006f1ae6;
  }
  iStack_34 = 0x6f18b3;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  uVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NC_ShangGongCnt_006f1b64);
  if (extraout_EDX == 0) {
    if (uVar3 < 0x32) {
LAB_006f18ce:
      iStack_34 = 0x6f18e4;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCDoSG_006f1bc8,
                   s_http___nc__s_qq_com_cgi_bin_cgi__006f1b8c);
      local_5c = *(undefined4 *)(local_8 + 0x20);
      local_58 = *(undefined4 *)(local_8 + 0x24);
      local_54 = *(undefined **)(local_8 + 0x28);
      local_50 = *(undefined4 *)(local_8 + 0x2c);
      iStack_34 = 1;
      puStack_38 = &local_c;
      puStack_3c = (undefined *)0x6f1917;
      FUN_006ebda4(local_8,CONCAT22((short)((uint)local_50 >> 0x10),0x10),&local_64);
      puStack_3c = (undefined *)0x6f1922;
      FUN_00405b74(&local_68,local_c);
      puStack_3c = (undefined *)0x6f192d;
      FUN_005e5b04(local_68,(int)register0x00000010 + -0x14);
      puStack_3c = (undefined *)0x6f193a;
      (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_cost_006f1bd4);
      if ((extraout_EDX_00 != 0) && (extraout_EDX_00 < 0)) {
        iStack_34 = 0x6f1964;
        uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NC_ShangGongCnt_006f1b64);
        *(undefined4 *)(DAT_0078dc08 + 0x634) = uVar4;
        *(int *)(DAT_0078dc08 + 0x634) = *(int *)(DAT_0078dc08 + 0x634) + 1;
        puStack_38 = *(undefined4 **)(DAT_0078dc08 + 0x634);
        iStack_34 = (int)puStack_38 >> 0x1f;
        puStack_3c = (undefined *)0x6f199d;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NC_ShangGongCnt_006f1b64);
        puStack_3c = (undefined *)0x6f19a9;
        FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
        puStack_40 = &LAB_006f1a0f;
        puStack_44 = (undefined *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStack_44;
        uStack_48 = 0x6f19c4;
        puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00405374((int)register0x00000010 + -0x10,&DAT_006f1be8);
        uStack_48 = 0x6f19d1;
        uStack_48 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,&DAT_006f1bf4);
        puStack_4c = (undefined *)0x6f19df;
        puStack_4c = (undefined *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_type_006f1c00);
        local_50 = 0x6f19ed;
        uVar4 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_item_006f1c10);
        puVar1 = puStack_4c;
        puStack_4c = (undefined *)0x6f19fa;
        iVar5 = FUN_00709178(DAT_0078dc08,uVar4,puVar1);
        uStack_48 = 0x6f1a05;
        FUN_004055a4((int)register0x00000010 + -0x10,*(undefined4 *)(iVar5 + 0xc));
        puVar1 = puStack_3c;
        *in_FS_OFFSET = puStack_44;
        puStack_3c = &DAT_006f1c24;
        puStack_40 = *(undefined1 **)(local_8 + 0x18);
        puStack_44 = &DAT_006f1c34;
        uStack_48 = *(undefined4 *)(local_8 + 0x124);
        puStack_4c = &DAT_006f1c4c;
        local_54 = &DAT_006f1c58;
        local_58 = 0x6f1a54;
        local_50 = unaff_EBX;
        FUN_0040565c(&local_78,7,puVar1);
        local_58 = 0x6f1a5f;
        FUN_00405b74(&local_74,local_78);
        local_58 = local_74;
        local_5c = 0x6f1a72;
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_cost_006f1bd4,&local_7c);
        local_5c = local_7c;
        puStack_60 = &LAB_006f1c64;
        local_64 = 0x6f1a8d;
        FUN_0040d0a8(*(undefined4 *)(DAT_0078dc08 + 0x634),&local_84);
        local_64 = 0x6f1a98;
        FUN_00405b74(&local_80,local_84);
        local_64 = local_80;
        local_68 = &DAT_006f1c74;
        local_6c = 0x6f1aad;
        FUN_00405c68(&local_70,5);
        iStack_34 = 0x6f1ab8;
        FUN_00405564(&local_6c,local_70);
        iStack_34 = 0x6f1aca;
        FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
      }
      puVar2 = puStack_28;
      *in_FS_OFFSET = uStack_30;
      puStack_28 = (undefined1 *)0x6f1ae6;
      FUN_00407300((int)register0x00000010 + -0x14,uStack_30,puVar2);
      goto LAB_006f1ae6;
    }
  }
  else if (extraout_EDX < 0) goto LAB_006f18ce;
  *in_FS_OFFSET = uStack_30;
LAB_006f1ae6:
  puVar2 = uStack_1c;
  *in_FS_OFFSET = uStack_24;
  uStack_1c = &LAB_006f1b58;
  puStack_20 = (undefined1 *)0x6f1afb;
  FUN_004052dc(&local_84,uStack_24,puVar2);
  puStack_20 = (undefined1 *)0x6f1b08;
  FUN_00405a00(&local_80,2);
  puStack_20 = (undefined1 *)0x6f1b10;
  FUN_004052dc(&local_78);
  puStack_20 = (undefined1 *)0x6f1b1d;
  FUN_00405a00(&local_74,2);
  puStack_20 = (undefined1 *)0x6f1b25;
  FUN_004052dc(&local_6c);
  puStack_20 = (undefined1 *)0x6f1b2d;
  FUN_004059e8(&local_68);
  puStack_20 = (undefined1 *)0x6f1b3b;
  FUN_00405f08(&local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x6f1b43;
  FUN_00407300((int)register0x00000010 + -0x14);
  puStack_20 = (undefined1 *)0x6f1b50;
  FUN_00405300((int)register0x00000010 + -0x10,2);
  return;
}

