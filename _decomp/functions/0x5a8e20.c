// rea decompile_all
// name: FUN_005a8e20
// address: 0x5a8e20
// body: available
// range: 0x5a8e20-0x5a8ff0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a8e46 (push 0x5a9021 followed by fs-segment stack chaining); handler 0x5a9021 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a8f2a (push 0x5a8ff1 followed by fs-segment stack chaining); handler 0x5a8ff1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005a8e55) */

void FUN_005a8e20(int *param_1,undefined4 *param_2,char param_3,uint param_4,int param_5)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  uint uStack_3c;
  int iStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  uint local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_c = 0;
  puStack_30 = &LAB_005a9021;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_1;
  if ((param_5 == 0) || (-1 < param_5)) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if ((param_5 == 0) && (puVar1 = (undefined1 *)((int)register0x00000010 + -4), param_4 == 0)) {
      iStack_38 = 0x5a8e99;
      param_4 = (**(code **)*param_2)();
      iStack_38 = 0;
      uStack_3c = 0;
      puStack_40 = (undefined1 *)0x5a8eaa;
      FUN_0042bae8(param_2);
      param_5 = extraout_EDX_01;
      puVar1 = puStack_2c;
    }
  }
  else {
    iStack_38 = 0x5a8e60;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    local_14 = FUN_0042bac8(param_2);
    iStack_38 = 0x5a8e6c;
    local_10 = extraout_EDX;
    uVar2 = (**(code **)*param_2)();
    param_4 = uVar2 - local_14;
    param_5 = (extraout_EDX_00 - local_10) - (uint)(uVar2 < local_14);
    iStack_38 = local_10;
    uStack_3c = local_14;
    puStack_40 = (undefined1 *)0x5a8e85;
    FUN_0042bae8(param_2);
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  if (param_3 == '\0') goto LAB_005a8f0f;
  if ((char)local_8[0x22] != '\0') {
    iStack_38 = param_5;
    uStack_3c = param_4;
    puStack_40 = (undefined1 *)0x5a8eca;
    FUN_005a811c(local_8,1);
    goto LAB_005a8f0f;
  }
  if (param_5 == 0) {
    if (0x7fffffff < param_4) {
LAB_005a8edf:
      iStack_38 = 0x5a8eec;
      FUN_004077e0(PTR_PTR_00786b20,&local_18);
      iStack_38 = 0x5a8efb;
      FUN_00594e4c(PTR_PTR_005a77d4,1,local_18);
      iStack_38 = 0x5a8f00;
      FUN_00404c50();
    }
  }
  else if (0 < param_5) goto LAB_005a8edf;
  iStack_38 = 0x5a8f0f;
  FUN_005a80a8(local_8,param_4,1);
LAB_005a8f0f:
  iStack_38 = param_5;
  uStack_3c = param_4;
  puStack_40 = (undefined1 *)0x5a8f1f;
  (**(code **)(*local_8 + 0x34))(local_8,1);
  puStack_44 = &LAB_005a8ff1;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406a34(&local_c,PTR_DAT_005952f4,1,local_8[0x30]);
  do {
    if (param_5 == 0) {
      if (param_4 == 0) goto LAB_005a8fcb;
    }
    else if (param_5 < 1) {
LAB_005a8fcb:
      *in_FS_OFFSET = uStack_48;
      puStack_40 = &LAB_005a8ff8;
      puStack_44 = (undefined1 *)0x5a8fe2;
      (**(code **)(*local_8 + 0x3c))(local_8,1);
      puStack_44 = (undefined1 *)0x5a8ff0;
      FUN_00406b60(&local_c,PTR_DAT_005952f4);
      return;
    }
    FUN_00406858(local_c);
    uVar3 = FUN_0059862c();
    uVar2 = FUN_00594f1c(PTR_DAT_00594ebc,param_2,&local_c,0,uVar3);
    if ((int)uVar2 < 1) {
      FUN_004077e0(PTR_PTR_00786878,&local_1c);
      FUN_00594e4c(PTR_PTR_005a6d4c,1,local_1c);
      FUN_00404c50();
    }
    (**(code **)(*local_8 + 0x84))(local_8,local_c,uVar2,0);
    bVar4 = param_4 < uVar2;
    param_4 = param_4 - uVar2;
    param_5 = (param_5 - ((int)uVar2 >> 0x1f)) - (uint)bVar4;
  } while( true );
}

