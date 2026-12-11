// rea decompile_all
// name: FUN_006da0a4
// address: 0x6da0a4
// body: available
// range: 0x6da0a4-0x6da243 inclusive
// range: 0x6da25c-0x6da271 inclusive
// range: 0x6da27c-0x6da2cc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da0cd (push 0x6da2cd followed by fs-segment stack chaining); handler 0x6da2cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da0db (push 0x6da272 followed by fs-segment stack chaining); handler 0x6da272 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da174 (push 0x6da244 followed by fs-segment stack chaining); handler 0x6da244 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006da0a4(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  int *local_30;
  undefined1 *local_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (int *)0x6da0c2;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = (int *)&LAB_006da2cd;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = (int *)&LAB_006da272;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6da0e9;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74((int)register0x00000010 + -0x1c,local_8);
  puStack_38 = (undefined1 *)0x6da0f4;
  FUN_005e5b04(unaff_EDI,&local_c);
  if (DAT_0078db54 == 0) {
    puStack_38 = (undefined1 *)0x6da109;
    DAT_0078db54 = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  if (local_c != (int *)0x0) {
    puStack_38 = (undefined1 *)0x6da121;
    iVar5 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
    if (iVar5 != 0) {
      puStack_38 = (undefined1 *)0x6da13f;
      iVar5 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
      iVar5 = *(int *)(iVar5 + 8);
      if (-1 < iVar5 + -1) {
        local_10 = 0;
        do {
          puStack_38 = (undefined1 *)0x6da166;
          puVar3 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_006cc560);
          puStack_3c = &LAB_006da244;
          uStack_40 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_40;
          puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
          FUN_005ecadc(uVar4,local_10,&local_20);
          uVar4 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006da30c);
          *puVar3 = uVar4;
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
          FUN_005ecadc(uVar4,local_10,&local_24);
          uVar4 = (**(code **)(*local_24 + 0x34))(local_24,u_coupon_006da318);
          puVar3[1] = uVar4;
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
          FUN_005ecadc(uVar4,local_10,&local_28);
          uVar4 = (**(code **)(*local_28 + 0x34))(local_28,u_money_006da32c);
          puVar3[2] = uVar4;
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_coupon_money_change_006da2e0);
          FUN_005ecadc(uVar4,local_10,&local_30);
          (**(code **)(*local_30 + 0x4c))(local_30,u_desc_006da33c,&local_2c);
          FUN_00405564(puVar3 + 3,local_2c);
          FUN_00428b94(DAT_0078db54,puVar3);
          *in_FS_OFFSET = uStack_40;
          local_10 = local_10 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      puVar1 = local_2c;
      *in_FS_OFFSET = uStack_34;
      local_2c = (undefined1 *)0x6da284;
      FUN_00407300(&local_c,uStack_34,puVar1);
      goto LAB_006da284;
    }
  }
  *in_FS_OFFSET = uStack_34;
LAB_006da284:
  piVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006da2d4;
  local_24 = (int *)0x6da299;
  FUN_00407300(&local_30,local_28,piVar2);
  local_24 = (int *)0x6da2a1;
  FUN_004059e8(&local_2c);
  local_24 = (int *)0x6da2b4;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,3);
  local_24 = (int *)0x6da2bc;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (int *)0x6da2c4;
  FUN_00407300(&local_c);
  local_24 = (int *)0x6da2cc;
  FUN_004052dc(&local_8);
  return;
}

