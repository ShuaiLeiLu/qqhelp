// rea decompile_all
// name: FUN_005b7fac
// address: 0x5b7fac
// body: available
// range: 0x5b7fac-0x5b811c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b7fcc (push 0x5b811d followed by fs-segment stack chaining); handler 0x5b811d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b7fac(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined *local_40;
  undefined **local_3c;
  undefined *local_38;
  undefined *local_34;
  undefined **local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined **local_24;
  undefined *local_20;
  undefined *local_1c;
  undefined **local_18;
  undefined *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_50 = &LAB_005b811d;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  uVar4 = 0;
  FUN_004057fc(param_1,1,3,&local_10);
  local_40 = &DAT_005b8134;
  local_3c = &PTR_DAT_005b8140;
  local_38 = &DAT_005b814c;
  local_34 = &DAT_005b8158;
  local_30 = &PTR_DAT_005b8164;
  local_2c = &DAT_005b8170;
  local_28 = &DAT_005b817c;
  local_24 = &PTR_DAT_005b8188;
  local_20 = &DAT_005b8194;
  local_1c = &DAT_005b81a0;
  local_18 = &PTR_u_OFullBag_00766f6c_2_005b81ac;
  local_14 = &DAT_005b81b8;
  iVar3 = FUN_0059766c(local_10,&local_40,0xb,uVar4);
  *(int *)(param_4 + -0x14) = iVar3 + 1;
  if (*(int *)(param_4 + -0x14) == 0) {
    FUN_00405374(&local_8,param_1);
    FUN_005b7c54(&local_8,1,2,&local_c);
    if (local_c != 0) {
      if ((local_8 != 0) && (cVar2 = FUN_00597ce4(local_8,1,1), cVar2 != '\0')) {
        FUN_004124e0(PTR_DAT_0040ba38,1,s_Invalid_Cookie_Month_005b81c4);
        FUN_00404c50();
      }
      cVar2 = FUN_0040d268(local_c,param_4 + -0x14);
      if ((cVar2 != '\0') && ((*(int *)(param_4 + -0x14) < 1 || (0xc < *(int *)(param_4 + -0x14)))))
      {
        FUN_004124e0(PTR_DAT_0040ba38,1,s_Invalid_Cookie_Month_005b81c4);
        FUN_00404c50();
      }
    }
  }
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_005b8124;
  puStack_50 = (undefined1 *)0x5b811c;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

