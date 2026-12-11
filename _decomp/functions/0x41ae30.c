// rea decompile_all
// name: FUN_0041ae30
// address: 0x41ae30
// body: available
// range: 0x41ae30-0x41b074 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41ae4d (push 0x41b075 followed by fs-segment stack chaining); handler 0x41b075 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ae30(int param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_38;
  int local_34;
  undefined1 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 8;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_18 = &LAB_0041b075;
  local_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  if (param_1 < -0x7ffdfff5) {
    if (param_1 == -0x7ffdfff6) {
      local_20 = (undefined4 *)0x41af06;
      local_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007866c4,&local_c);
      local_20 = (undefined4 *)0x41af15;
      FUN_004124e0(PTR_DAT_0041a74c,1,local_c);
      local_20 = (undefined4 *)0x41af1a;
      FUN_00404c50();
      goto LAB_0041b04d;
    }
    if (param_1 < -0x7ffdfffa) {
      if (param_1 == -0x7ffdfffb) {
        local_20 = (undefined4 *)0x41aec4;
        local_14 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041aba8();
        goto LAB_0041b04d;
      }
      if (param_1 == -0x7fffbfff) {
        local_20 = (undefined4 *)0x41af78;
        local_14 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004077e0(PTR_PTR_00786f60,&local_18);
        local_20 = (undefined4 *)0x41af87;
        FUN_004124e0(PTR_DAT_0041a9ac,1,local_18);
        local_20 = (undefined4 *)0x41af8c;
        FUN_00404c50();
        goto LAB_0041b04d;
      }
      if (param_1 == -0x7fff0001) {
        local_20 = (undefined4 *)0x41afe7;
        local_14 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004077e0(PTR_PTR_007866c0,&local_24);
        local_20 = (undefined4 *)0x41aff6;
        FUN_004124e0(PTR_DAT_0041aa78,1,local_24);
        local_20 = (undefined4 *)0x41affb;
        FUN_00404c50();
        goto LAB_0041b04d;
      }
    }
    else {
      if (param_1 == -0x7ffdfff8) {
        local_20 = (undefined4 *)0x41aed6;
        local_14 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004077e0(PTR_PTR_00787540,&local_8);
        local_20 = (undefined4 *)0x41aee5;
        FUN_004124e0(PTR_DAT_0041a814,1,local_8);
        local_20 = (undefined4 *)0x41aeea;
        FUN_00404c50();
        goto LAB_0041b04d;
      }
      if (param_1 == -0x7ffdfff7) {
        local_20 = (undefined4 *)0x41aef4;
        local_14 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0041ac98();
        goto LAB_0041b04d;
      }
    }
  }
  else {
    if (param_1 == -0x7ffdfff5) {
      local_20 = (undefined4 *)0x41af2c;
      FUN_004077e0(PTR_PTR_007872d8,(int)register0x00000010 + -0x10);
      local_20 = (undefined4 *)0x41af3b;
      FUN_004124e0(PTR_DAT_0041a878,1,unaff_EBX);
      local_20 = (undefined4 *)0x41af40;
      FUN_00404c50();
      goto LAB_0041b04d;
    }
    if (param_1 == -0x7ffdfff3) {
      local_20 = (undefined4 *)0x41af52;
      local_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_00787700,&local_14);
      local_20 = (undefined4 *)0x41af61;
      FUN_004124e0(PTR_DAT_0041a8dc,1,local_14);
      local_20 = (undefined4 *)0x41af66;
      FUN_00404c50();
      goto LAB_0041b04d;
    }
    if (param_1 == -0x7ff8fff2) {
      local_20 = (undefined4 *)0x41af9e;
      local_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007868ac,&local_1c);
      local_20 = (undefined4 *)0x41afad;
      FUN_004124e0(PTR_DAT_0041aa10,1,local_1c);
      local_20 = (undefined4 *)0x41afb2;
      FUN_00404c50();
      goto LAB_0041b04d;
    }
    if (param_1 == -0x7ff8ffa9) {
      local_20 = (undefined4 *)0x41afc4;
      local_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007868fc,&local_20);
      puVar1 = local_20;
      local_20 = (undefined4 *)0x41afd3;
      FUN_004124e0(PTR_DAT_0041a7b0,1,puVar1);
      local_20 = (undefined4 *)0x41afd8;
      FUN_00404c50();
      goto LAB_0041b04d;
    }
  }
  local_3c = *(undefined4 *)PTR_PTR_0078756c;
  local_38 = 0xb;
  local_30 = 0;
  local_20 = (undefined4 *)0x41b01c;
  local_34 = param_1;
  local_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00411c98(param_1,&local_40);
  local_2c = local_40;
  local_20 = &local_3c;
  local_24 = 2;
  local_28 = 0x41b039;
  FUN_004077e0(PTR_PTR_00786c34,&local_44);
  local_28 = 0x41b048;
  FUN_0041251c(PTR_DAT_0040c27c,1,local_44);
  local_28 = 0x41b04d;
  FUN_00404c50();
LAB_0041b04d:
  puVar2 = local_14;
  *in_FS_OFFSET = local_1c;
  local_14 = &LAB_0041b07c;
  local_18 = (undefined1 *)0x41b067;
  FUN_00405300(&local_44,2,puVar2);
  local_18 = (undefined1 *)0x41b074;
  FUN_00405300(&local_24,8);
  return;
}

