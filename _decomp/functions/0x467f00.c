// rea decompile_all
// name: FUN_00467f00
// address: 0x467f00
// body: available
// range: 0x467f00-0x46805e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467f3e (push 0x468099 followed by fs-segment stack chaining); handler 0x468099 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467f5b (push 0x46807c followed by fs-segment stack chaining); handler 0x46807c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x467f94 (push 0x46805f followed by fs-segment stack chaining); handler 0x46805f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00467f00(int param_1,HIMAGELIST param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  HDC pHVar3;
  int i;
  undefined4 *in_FS_OFFSET;
  int iVar4;
  int iVar5;
  UINT UVar6;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 local_2c [16];
  undefined4 local_1c;
  undefined4 local_18;
  int *local_14;
  int *local_10;
  HIMAGELIST local_c;
  undefined4 local_8;
  
  puStack_3c = *(undefined1 **)(param_1 + 0x30);
  puStack_40 = local_2c;
  uStack_44 = 0x467f2b;
  local_c = param_2;
  local_8 = param_1;
  FUN_0042742c(0,0,*(undefined4 *)(param_1 + 0x34));
  puStack_3c = (undefined1 *)0x467f33;
  FUN_00468bbc(local_8);
  puStack_40 = &LAB_00468099;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x467f4d;
  puStack_3c = local_2c + 0x28;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_4c = &LAB_0046807c;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x467f6c;
  puStack_48 = local_2c + 0x28;
  (**(code **)(*local_10 + 0x34))(local_10,*(undefined4 *)(local_8 + 0x30));
  puStack_54 = (undefined1 *)0x467f7a;
  (**(code **)(*local_10 + 0x40))(local_10,*(undefined4 *)(local_8 + 0x34));
  puStack_54 = (undefined1 *)0x467f86;
  local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_58 = &LAB_0046805f;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = local_2c + 0x28;
  FUN_0043c798(local_14,1);
  (**(code **)(*local_14 + 0x34))(local_14,*(undefined4 *)(local_8 + 0x30));
  (**(code **)(*local_14 + 0x40))(local_14,*(undefined4 *)(local_8 + 0x34));
  iVar2 = ImageList_GetImageCount(local_c);
  if (-1 < iVar2 + -1) {
    i = 0;
    do {
      if ((param_3 == -1) || (i == param_3)) {
        local_18 = FUN_0043b8dc(local_10);
        FUN_00436904(local_18,local_2c);
        UVar6 = 0;
        iVar5 = 0;
        iVar4 = 0;
        pHVar3 = (HDC)FUN_00436ed0(local_18);
        ImageList_Draw(local_c,i,pHVar3,iVar4,iVar5,UVar6);
        local_1c = FUN_0043b8dc(local_14);
        FUN_00436904(local_1c,local_2c);
        UVar6 = 0x10;
        iVar5 = 0;
        iVar4 = 0;
        pHVar3 = (HDC)FUN_00436ed0(local_1c);
        ImageList_Draw(local_c,i,pHVar3,iVar4,iVar5,UVar6);
        FUN_004676c4(local_8,local_10,local_14);
      }
      i = i + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_54;
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_00468066;
  puStack_58 = (undefined1 *)0x46805e;
  FUN_004043ac(local_14,uStack_5c,puVar1);
  return;
}

