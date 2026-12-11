// rea decompile_all
// name: FUN_00714080
// address: 0x714080
// body: available
// range: 0x714080-0x7142e2 inclusive
// range: 0x7142f7-0x714316 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7140b9 (push 0x71436a followed by fs-segment stack chaining); handler 0x71436a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7140d1 (push 0x714317 followed by fs-segment stack chaining); handler 0x714317 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7140e9 (push 0x7142e3 followed by fs-segment stack chaining); handler 0x7142e3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00714080(int param_1)

{
  int *piVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined2 extraout_var;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 *puVar9;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int iStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_84 = (undefined1 *)0x7140ae;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0071436a;
  iStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_8c;
  *(undefined1 *)(local_8 + 0x656) = 0;
  puStack_94 = &LAB_00714317;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  *(undefined1 *)(local_8 + 0x655) = 1;
  uVar8 = 1;
  puStack_a0 = &LAB_007142e3;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMyWorkList_007143c4,
               s_http___nc_qzone_qq_com_cgi_bin_c_00714380);
  puVar9 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xed),local_64,puVar9,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007143d8,&local_6c);
  FUN_00405cb0(local_6c,&DAT_007143e8);
  if ((bool)uVar8) {
    iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_product_007143f0);
    iVar4 = *(int *)(iVar4 + 8);
    FUN_00406a34(local_8 + 0x660,PTR_DAT_006ebb60,1,iVar4);
    if (-1 < iVar4 + -1) {
      iVar7 = 0;
      do {
        uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_product_007143f0);
        FUN_005ecadc(uVar5,iVar7,&local_70);
        uVar5 = (**(code **)(*local_70 + 0x34))(local_70,&DAT_00714404);
        uVar5 = FUN_0070c0e4(local_8,uVar5);
        *(undefined4 *)(*(int *)(local_8 + 0x660) + iVar7 * 8) = uVar5;
        uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_product_007143f0);
        FUN_005ecadc(uVar5,iVar7,&local_74);
        uVar5 = (**(code **)(*local_74 + 0x34))(local_74,&PTR_LAB_00714410);
        *(undefined4 *)(*(int *)(local_8 + 0x660) + 4 + iVar7 * 8) = uVar5;
        if ((*(char *)(local_8 + 0x140) == '\0') && (*(char *)(local_8 + 0x196) != '\0')) {
          cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleRecipe_0071441c);
          if (cVar3 != '\0') {
            iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_00714440
                              );
            FUN_00714760(local_8,**(undefined4 **)(*(int *)(local_8 + 0x660) + iVar7 * 8),
                         *(int *)(*(int *)(local_8 + 0x660) + 4 + iVar7 * 8) - iVar6);
            iVar6 = *(int *)(*(int *)(local_8 + 0x660) + 4 + iVar7 * 8);
            iVar2 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
            (**(code **)(iVar2 + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_RadioGroup_WorkEdt_00714440,iVar2,
                       iVar6,iVar6 >> 0x1f);
            iVar6 = FUN_0043db58();
            piVar1 = (int *)(*(int *)(local_8 + 0x660) + 4 + iVar7 * 8);
            *piVar1 = *piVar1 - iVar6;
          }
        }
        iVar7 = iVar7 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(undefined1 *)(local_8 + 0x655) = 0;
  }
  iVar4 = iStack_a4;
  *in_FS_OFFSET = (int)puVar9;
  iStack_a4 = 0x7142ff;
  FUN_00407300(&local_10,puVar9,iVar4);
  *in_FS_OFFSET = (int)puStack_a0;
  *(undefined1 *)(local_8 + 0x656) = 1;
  return;
}

