// rea decompile_all
// name: FUN_007465ac
// address: 0x7465ac
// body: available
// range: 0x7465ac-0x746858 inclusive
// range: 0x746863-0x7468b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7465ed (push 0x7468b7 followed by fs-segment stack chaining); handler 0x7468b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7465fb (push 0x746859 followed by fs-segment stack chaining); handler 0x746859 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007465ac(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar4;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_44;
  undefined4 local_40;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_80 = (int *)0x0;
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_90 = (undefined1 *)0x7465e2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_007468b7;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  uVar5 = 1;
  puStack_a0 = &LAB_00746859;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCCheckTimeSeed_00746908,
               s_https___nc__s_qq_com_cgi_bin_que_007468d0);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 1;
  local_40 = 0;
  puVar6 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x4e),local_64,puVar6,1);
  FUN_00405b74(&local_68,local_8);
  FUN_005e5b04(local_68,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0074691c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0074692c);
  if ((bool)uVar5) {
    iVar1 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      do {
        uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
        FUN_005ecadc(uVar2,iVar4,&local_70);
        iVar3 = (**(code **)(*local_70 + 0x34))(local_70,u_itemtype_00746944);
        if ((extraout_EDX == 0) && (iVar3 == 1)) {
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
          FUN_005ecadc(uVar2,iVar4,&local_74);
          uVar2 = (**(code **)(*local_74 + 0x34))(local_74,u_itemid_0074695c);
          local_10 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar2);
          if (local_10 != 0) {
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
            FUN_005ecadc(uVar2,iVar4,&local_78);
            uVar2 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_00746970);
            *(undefined4 *)(local_10 + 4) = uVar2;
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
            FUN_005ecadc(uVar2,iVar4,&local_7c);
            uVar2 = (**(code **)(*local_7c + 0x34))(local_7c,u_limitmax_0074697c);
            *(undefined4 *)(local_10 + 8) = uVar2;
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_shop_00746934);
            FUN_005ecadc(uVar2,iVar4,&local_80);
            uVar2 = (**(code **)(*local_80 + 0x34))(local_80,u_curnum_00746994);
            *(undefined4 *)(local_10 + 0xc) = uVar2;
            *(undefined1 *)(local_10 + 0x25) = 1;
            *(undefined4 *)(local_10 + 0x18) = 99;
          }
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    FUN_00406a34(*(int *)PTR_DAT_00787630 + 0x30,PTR_DAT_006c1258,1,0);
    iVar1 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      do {
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4) + 0x25) != '\0')
        {
          iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 0x30));
          FUN_00406a34(*(int *)PTR_DAT_00787630 + 0x30,PTR_DAT_006c1258,1,iVar3 + 1);
          *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 0x30) + iVar3 * 4) =
               *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar4 * 4);
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  iVar1 = iStack_a4;
  *in_FS_OFFSET = (int)puVar6;
  iStack_a4 = 0x74686b;
  FUN_00407300(&local_c,puVar6,iVar1);
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_007468be;
  puStack_9c = (undefined1 *)0x74688b;
  FUN_00405f54(&local_80,PTR_DAT_005e53f8,5);
  puStack_9c = (undefined1 *)0x746898;
  FUN_00405a00(&local_6c,2);
  puStack_9c = (undefined1 *)0x7468a6;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x7468ae;
  FUN_00407300(&local_c);
  puStack_9c = (undefined1 *)0x7468b6;
  FUN_004052dc(&local_8);
  return;
}

