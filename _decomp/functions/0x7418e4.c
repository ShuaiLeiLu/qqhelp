// rea decompile_all
// name: FUN_007418e4
// address: 0x7418e4
// body: available
// range: 0x7418e4-0x741aa2 inclusive
// range: 0x741aad-0x741b15 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741912 (push 0x741b16 followed by fs-segment stack chaining); handler 0x741b16 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x741920 (push 0x741aa3 followed by fs-segment stack chaining); handler 0x741aa3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007418e4(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar5;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 *local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined *puStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 0x10;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  uStack_1c = (undefined1 *)0x741907;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00741b16;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar6 = 1;
  puStack_2c = &LAB_00741aa3;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x741939;
  puStack_28 = local_64 + 0x60;
  uStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBGetSeeds_00741b68,
               s_http___nc__s_qq_com_cgi_bin_cgi__00741b2c);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = (undefined1 *)0x0;
  uStack_34 = 1;
  puStack_38 = &local_c;
  uStack_3c = 0x74196a;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x8e),local_64);
  uStack_3c = 0x741975;
  FUN_00405b74(&local_68,local_c);
  uStack_3c = 0x741980;
  FUN_005e5b04(local_68,local_64 + 0x54);
  uStack_3c = 0x741990;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00741b7c,&local_6c);
  uStack_3c = 0x74199d;
  FUN_00405cb0(local_6c,&DAT_00741b8c);
  if ((bool)uVar6) {
    uStack_3c = 0x7419b0;
    iVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00741b94);
    iVar4 = *(int *)(iVar4 + 8);
    uStack_3c = 0x7419c0;
    FUN_00405374(local_64 + 0x50,&DAT_00741ba4);
    if (-1 < iVar4 + -1) {
      iVar5 = 0;
      do {
        uStack_40 = 0x7419de;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00741b94);
        uStack_40 = 0x7419e8;
        FUN_005ecadc(uVar2,iVar5,&local_7c);
        uStack_40 = 0x7419f5;
        uVar2 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00741bbc);
        uStack_40 = 0x741a03;
        iVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar2);
        uStack_40 = *(undefined4 *)(iVar3 + 0x10);
        puStack_44 = &DAT_00741bcc;
        uStack_48 = 0x741a18;
        FUN_0040565c(&local_78,3);
        uStack_48 = 0x741a23;
        FUN_00405b74(&local_74,local_78);
        uStack_48 = local_74;
        uStack_4c = 0x741a33;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00741b94);
        uStack_4c = 0x741a3d;
        FUN_005ecadc(uVar2,iVar5,&local_84);
        uStack_4c = 0x741a4d;
        (**(code **)(*local_84 + 0x4c))(local_84,&PTR_LAB_00741bd4,&local_80);
        uStack_4c = local_80;
        local_50 = &LAB_00741be0;
        local_54 = 0x741a62;
        FUN_00405c68(&local_70,3);
        uStack_3c = 0x741a6d;
        FUN_00405564(local_64 + 0x50,local_70);
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    uStack_3c = 0x741a87;
    FUN_006d28f8(PTR_DAT_006cc754,unaff_ESI,0xff);
    uStack_3c = 0x741a8f;
    FUN_006fc5f0(local_8);
    *(undefined1 *)(local_8 + 0x24c) = 0;
  }
  iVar4 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x741ab5;
  FUN_00407300(local_64 + 0x54,puStack_38,iVar4);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_00741b1d;
  puStack_28 = (undefined1 *)0x741aca;
  FUN_00407300(&local_84,puStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x741ad2;
  FUN_004059e8(&local_80);
  puStack_28 = (undefined1 *)0x741ada;
  FUN_00407300(&local_7c);
  puStack_28 = (undefined1 *)0x741ae2;
  FUN_004052dc(&local_78);
  puStack_28 = (undefined1 *)0x741aef;
  FUN_00405a00(&local_74,4);
  puStack_28 = (undefined1 *)0x741afd;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x741b05;
  FUN_004052dc(local_64 + 0x50);
  puStack_28 = (undefined1 *)0x741b0d;
  FUN_00407300(local_64 + 0x54);
  puStack_28 = (undefined1 *)0x741b15;
  FUN_004052dc(&local_c);
  return;
}

