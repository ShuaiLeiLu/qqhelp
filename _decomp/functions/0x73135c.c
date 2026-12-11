// rea decompile_all
// name: FUN_0073135c
// address: 0x73135c
// body: available
// range: 0x73135c-0x731538 inclusive
// range: 0x731543-0x731590 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73139b (push 0x731591 followed by fs-segment stack chaining); handler 0x731591 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7313ad (push 0x731539 followed by fs-segment stack chaining); handler 0x731539 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073135c(int param_1)

{
  undefined1 *puVar1;
  byte bVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  byte local_9;
  undefined4 local_8;
  
  local_7c = 0;
  local_78 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_8c = (undefined1 *)0x731390;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00731591;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  local_9 = 0;
  uVar6 = 1;
  puStack_9c = &LAB_00731539;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  puStack_98 = local_74 + 0x70;
  puStack_8c = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKExchangeHome_007315ec,
               s_http___nc_qzone_qq_com_cgi_bin_m_007315ac);
  puVar7 = &local_10;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x7e),local_74,puVar7,1);
  FUN_00405b74(&local_78,local_10);
  FUN_005e5b04(local_78,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00731604,&local_7c);
  FUN_00405cb0(local_7c,&DAT_00731614);
  if ((bool)uVar6) {
    uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_vt853_0073161c);
    *(undefined4 *)(local_8 + 0x318) = uVar3;
    uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_exShop_0073162c);
    FUN_006eabac(PTR_DAT_006cc700,uVar3,&local_18);
    uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_exShop2_00731640);
    FUN_006eabac(PTR_DAT_006cc700,uVar3,&local_1c);
    uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_exShopLimit_00731654);
    FUN_006eabac(PTR_DAT_006cc700,uVar3,&local_20);
    uVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_exShopLimit2_00731670);
    FUN_006eabac(PTR_DAT_006cc700,uVar3,&local_24);
    iVar5 = 0;
    iVar4 = FUN_0040559c(local_18);
    if (0 < iVar4) {
      do {
        iVar5 = iVar5 + 1;
        if ((*(char *)(local_18 + -1 + iVar4) == '1') && (*(char *)(local_20 + -1 + iVar4) == '0'))
        {
          bVar2 = FUN_007303f8(local_8,iVar5);
          local_9 = bVar2 | local_9;
        }
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    iVar5 = 0x1f;
    iVar4 = FUN_0040559c(local_1c);
    if (0 < iVar4) {
      do {
        iVar5 = iVar5 + 1;
        if ((*(char *)(local_1c + -1 + iVar4) == '1') && (*(char *)(local_24 + -1 + iVar4) == '0'))
        {
          bVar2 = FUN_007303f8(local_8,iVar5);
          local_9 = bVar2 | local_9;
        }
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  iVar4 = iStack_a0;
  *in_FS_OFFSET = (int)puVar7;
  iStack_a0 = 0x73154b;
  FUN_00407300(&local_14,puVar7,iVar4);
  puVar1 = puStack_94;
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_00731598;
  puStack_98 = (undefined1 *)0x731565;
  FUN_00405a00(&local_7c,2,puVar1);
  puStack_98 = (undefined1 *)0x731573;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x731580;
  FUN_00405300(&local_24,4);
  puStack_98 = (undefined1 *)0x731588;
  FUN_00407300(&local_14);
  puStack_98 = (undefined1 *)0x731590;
  FUN_004052dc(&local_10);
  return;
}

