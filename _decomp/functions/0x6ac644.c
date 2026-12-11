// rea decompile_all
// name: FUN_006ac644
// address: 0x6ac644
// body: available
// range: 0x6ac644-0x6ac8c8 inclusive
// range: 0x6ac8d3-0x6ac951 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ac689 (push 0x6ac952 followed by fs-segment stack chaining); handler 0x6ac952 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ac697 (push 0x6ac8c9 followed by fs-segment stack chaining); handler 0x6ac8c9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ac644(int param_1)

{
  uint *puVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar10;
  int *in_FS_OFFSET;
  undefined *puVar11;
  byte bVar12;
  undefined *puVar13;
  undefined4 *puVar14;
  int iStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int *local_54;
  undefined4 local_50;
  undefined1 local_4c [28];
  undefined4 local_30;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_5c = 0;
  local_60 = 0;
  local_64 = 0;
  local_68 = 0;
  local_58 = 0;
  local_54 = (int *)0x0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_78 = (undefined1 *)0x6ac67e;
  local_8 = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_7c = &LAB_006ac952;
  puStack_80 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_80;
  puStack_88 = &LAB_006ac8c9;
  iStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_8c;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCCheckBooksList_006ac9ac,
               s_http___mc_qzone_qq_com_cgi_bin_c_006ac968);
  puVar14 = &local_c;
  FUN_0069a0c4(local_8,0x44,local_4c,puVar14,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  (**(code **)(*local_10 + 0x24))(local_10,u_list_006ac9c4,&local_14);
  iVar4 = (**(code **)(*local_14 + 0x90))();
  iVar4 = *(int *)(iVar4 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      uVar5 = (**(code **)(*local_14 + 0x90))();
      FUN_005ecadc(uVar5,iVar10,&local_54);
      uVar5 = (**(code **)(*local_54 + 0x80))();
      iVar6 = FUN_006ac5d4(local_8,uVar5);
      *(undefined1 *)(iVar6 + 0x10) = 1;
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = *(int *)(DAT_0078da04 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      iVar6 = FUN_00428d5c(DAT_0078da04,iVar10);
      iVar6 = *(int *)(iVar6 + 8);
      iVar7 = FUN_00428d5c(DAT_0078da04,iVar10);
      if ((iVar6 <= *(int *)(iVar7 + 0xc)) &&
         (iVar6 = FUN_00428d5c(DAT_0078da04,iVar10), 0 < *(int *)(iVar6 + 8))) {
        iVar6 = FUN_00428d5c(DAT_0078da04,iVar10);
        bVar12 = *(byte *)(iVar6 + 0x10) ^ 1;
        iVar6 = FUN_00428d5c(DAT_0078da04,iVar10);
        *(byte *)(iVar6 + 0x11) = bVar12;
      }
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCGetBooksGift_006aca1c,
               s_http___mc_qzone_qq_com_cgi_bin_c_006ac9d8);
  iVar4 = *(int *)(DAT_0078da04 + 8);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    do {
      iVar6 = FUN_00428d5c(DAT_0078da04,iVar10);
      if (*(char *)(iVar6 + 0x11) != '\0') {
        puVar8 = (undefined4 *)FUN_00428d5c(DAT_0078da04,iVar10);
        local_30 = *puVar8;
        FUN_0069a0c4(local_8,0x43,local_4c,&local_c,1);
        FUN_00405b74(&local_58,local_c);
        FUN_005e5b04(local_58,&local_10);
        iVar6 = (**(code **)(*local_10 + 0x34))(local_10,&PTR_LAB_006aca30);
        if (extraout_EDX == 0) {
          if (iVar6 != 0) {
LAB_006ac836:
            puVar13 = &DAT_006aca40;
            iVar6 = FUN_00428d5c(DAT_0078da04,iVar10);
            uVar5 = *(undefined4 *)(iVar6 + 4);
            puVar11 = &DAT_006aca54;
            FUN_0040565c(&local_64,3);
            FUN_00405b74(&local_60,local_64);
            puVar8 = &local_60;
            (**(code **)(*local_10 + 0x4c))
                      (local_10,&PTR_LAB_006aca30,&local_68,puVar8,puVar11,uVar5,puVar13);
            FUN_00405ba0(puVar8,local_68);
            FUN_00405564(&local_5c,local_60);
            FUN_006e23a0(PTR_DAT_006cc7a8,local_5c,0xff);
            uVar9 = (**(code **)(*local_10 + 0x34))(local_10,&PTR_LAB_006aca30);
            puVar1 = (uint *)(local_8 + 0x30);
            uVar2 = *puVar1;
            *puVar1 = *puVar1 + uVar9;
            *(int *)(local_8 + 0x34) =
                 *(int *)(local_8 + 0x34) + extraout_EDX_00 + (uint)CARRY4(uVar2,uVar9);
          }
        }
        else if (0 < extraout_EDX) goto LAB_006ac836;
      }
      iVar10 = iVar10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iVar4 = iStack_8c;
  *in_FS_OFFSET = (int)puVar14;
  iStack_8c = 0x6ac8db;
  FUN_00407300(&local_10,puVar14,iVar4);
  iStack_8c = 0x6ac8e3;
  FUN_00407300(&local_14);
  puVar3 = puStack_80;
  *in_FS_OFFSET = (int)puStack_88;
  puStack_80 = &LAB_006ac959;
  puStack_84 = (undefined1 *)0x6ac8f8;
  FUN_004059e8(&local_68,puStack_88,puVar3);
  puStack_84 = (undefined1 *)0x6ac900;
  FUN_004052dc(&local_64);
  puStack_84 = (undefined1 *)0x6ac908;
  FUN_004059e8(&local_60);
  puStack_84 = (undefined1 *)0x6ac910;
  FUN_004052dc(&local_5c);
  puStack_84 = (undefined1 *)0x6ac918;
  FUN_004059e8(&local_58);
  puStack_84 = (undefined1 *)0x6ac920;
  FUN_00407300(&local_54);
  puStack_84 = (undefined1 *)0x6ac928;
  FUN_004059e8(&local_50);
  puStack_84 = (undefined1 *)0x6ac936;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_84 = (undefined1 *)0x6ac949;
  FUN_00405f54(&local_14,PTR_DAT_005e53f8,2);
  puStack_84 = (undefined1 *)0x6ac951;
  FUN_004052dc(&local_c);
  return;
}

