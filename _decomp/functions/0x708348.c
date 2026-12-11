// rea decompile_all
// name: FUN_00708348
// address: 0x708348
// body: available
// range: 0x708348-0x7085d4 inclusive
// range: 0x7085df-0x70865d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70838d (push 0x70865e followed by fs-segment stack chaining); handler 0x70865e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70839b (push 0x7085d5 followed by fs-segment stack chaining); handler 0x7085d5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00708348(int param_1)

{
  uint *puVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  uint uVar9;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar10;
  int *in_FS_OFFSET;
  undefined4 *puVar11;
  undefined *puVar12;
  byte bVar13;
  undefined *puVar14;
  undefined4 *puVar15;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  int *local_6c;
  undefined4 local_68;
  undefined1 local_64 [32];
  int local_44;
  int local_40;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_74 = 0;
  local_78 = 0;
  local_7c = 0;
  local_80 = 0;
  local_70 = 0;
  local_6c = (int *)0x0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_90 = (undefined1 *)0x708382;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_0070865e;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  puStack_a0 = &LAB_007085d5;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCCheckBooksList_007086b4,
               s_http___nc_qzone_qq_com_cgi_bin_c_00708674);
  puVar15 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x31),local_64,puVar15,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x24))(local_10,u_list_007086cc,&local_14);
  iVar4 = (**(code **)(*local_14 + 0x90))();
  iVar4 = *(int *)(iVar4 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      uVar5 = (**(code **)(*local_14 + 0x90))();
      FUN_005ecadc(uVar5,iVar10,&local_6c);
      uVar5 = (**(code **)(*local_6c + 0x80))();
      iVar6 = FUN_00708768(local_8,uVar5);
      *(undefined1 *)(iVar6 + 0x10) = 1;
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = *(int *)(DAT_0078dc14 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10);
      iVar6 = *(int *)(iVar6 + 8);
      iVar7 = FUN_00428d5c(DAT_0078dc14,iVar10);
      if ((iVar6 <= *(int *)(iVar7 + 0xc)) &&
         (iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10), 0 < *(int *)(iVar6 + 8))) {
        iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10);
        bVar13 = *(byte *)(iVar6 + 0x10) ^ 1;
        iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10);
        *(byte *)(iVar6 + 0x11) = bVar13;
      }
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCGetBooksGift_00708720,
               s_http___nc_qzone_qq_com_cgi_bin_c_007086e0);
  iVar4 = *(int *)(DAT_0078dc14 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10);
      if (*(char *)(iVar6 + 0x11) != '\0') {
        piVar8 = (int *)FUN_00428d5c(DAT_0078dc14,iVar10);
        local_44 = *piVar8;
        local_40 = local_44 >> 0x1f;
        FUN_006ebda4(local_8,CONCAT22((short)(local_44 >> 0x1f),0x30),local_64,&local_c,1);
        FUN_00405b74(&local_70,local_c);
        FUN_005e5b04(local_70,&local_10);
        iVar6 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00708734);
        if (extraout_EDX == 0) {
          if (iVar6 != 0) {
LAB_00708542:
            puVar14 = &DAT_00708744;
            iVar6 = FUN_00428d5c(DAT_0078dc14,iVar10);
            uVar5 = *(undefined4 *)(iVar6 + 4);
            puVar12 = &DAT_00708758;
            FUN_0040565c(&local_7c,3);
            FUN_00405b74(&local_78,local_7c);
            puVar11 = &local_78;
            (**(code **)(*local_10 + 0x4c))
                      (local_10,&DAT_00708734,&local_80,puVar11,puVar12,uVar5,puVar14);
            FUN_00405ba0(puVar11,local_80);
            FUN_00405564(&local_74,local_78);
            FUN_006d28f8(PTR_DAT_006cc754,local_74,0xff);
            uVar9 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00708734);
            puVar1 = (uint *)(local_8 + 0x30);
            uVar2 = *puVar1;
            *puVar1 = *puVar1 + uVar9;
            *(int *)(local_8 + 0x34) =
                 *(int *)(local_8 + 0x34) + extraout_EDX_00 + (uint)CARRY4(uVar2,uVar9);
          }
        }
        else if (0 < extraout_EDX) goto LAB_00708542;
      }
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = iStack_a4;
  *in_FS_OFFSET = (int)puVar15;
  iStack_a4 = 0x7085e7;
  FUN_00407300(&local_10,puVar15,iVar4);
  iStack_a4 = 0x7085ef;
  FUN_00407300(&local_14);
  puVar3 = puStack_98;
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_00708665;
  puStack_9c = (undefined1 *)0x708604;
  FUN_004059e8(&local_80,puStack_a0,puVar3);
  puStack_9c = (undefined1 *)0x70860c;
  FUN_004052dc(&local_7c);
  puStack_9c = (undefined1 *)0x708614;
  FUN_004059e8(&local_78);
  puStack_9c = (undefined1 *)0x70861c;
  FUN_004052dc(&local_74);
  puStack_9c = (undefined1 *)0x708624;
  FUN_004059e8(&local_70);
  puStack_9c = (undefined1 *)0x70862c;
  FUN_00407300(&local_6c);
  puStack_9c = (undefined1 *)0x708634;
  FUN_004059e8(&local_68);
  puStack_9c = (undefined1 *)0x708642;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x708655;
  FUN_00405f54(&local_14,PTR_DAT_005e53f8,2);
  puStack_9c = (undefined1 *)0x70865d;
  FUN_004052dc(&local_c);
  return;
}

