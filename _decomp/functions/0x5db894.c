// rea decompile_all
// name: FUN_005db894
// address: 0x5db894
// body: available
// range: 0x5db894-0x5dbb71 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5db8b8 (push 0x5dbb72 followed by fs-segment stack chaining); handler 0x5dbb72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005db894(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_34 = &LAB_005dbb72;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  if (param_2 < 0x2002) {
    if (param_2 == 0x2001) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_00786778,param_5);
      uVar2 = (**(code **)PTR_DAT_007867b4)();
      FUN_004054d4(param_4,uVar2,param_1);
    }
    else if (param_2 == 0x10) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007866a8,param_5);
      uVar2 = (**(code **)PTR_DAT_007867b4)();
      FUN_004054d4(param_4,uVar2,param_1);
    }
    else if (param_2 == 0x20) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_LAB_00786bdc,param_5);
      uVar2 = (**(code **)PTR_DAT_007867b4)();
      FUN_004054d4(param_4,uVar2,param_1);
    }
    else if (param_2 == 0x1001) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007864a8,param_5);
      uVar2 = (**(code **)PTR_DAT_007867b4)();
      FUN_004054d4(param_4,uVar2,param_1);
    }
    else {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      if (param_2 == 0x1002) {
        if (param_3 < 0) {
          puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_004077e0(PTR_PTR_00786dec,param_5);
        }
        else if (param_3 == 0) {
          puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_004077e0(PTR_PTR_00787644,param_5);
        }
        else {
          puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_004077e0(PTR_PTR_00786de0,param_5);
        }
        uVar2 = (**(code **)PTR_DAT_007867b4)();
        FUN_004054d4(param_4,uVar2,param_1);
      }
    }
  }
  else if (param_2 == 0x2002) {
    if (param_3 < 0) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_007870b8,param_5);
    }
    else if (param_3 == 0) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_00786558,param_5);
    }
    else {
      FUN_004077e0(PTR_PTR_007870a0,param_5);
    }
    uVar2 = (**(code **)PTR_DAT_007867b4)();
    FUN_004054d4(param_4,uVar2,param_1);
  }
  else if (param_2 == 0x4000) {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004077e0(PTR_PTR_00786a2c,&local_c);
    uVar2 = local_c;
    local_14 = (**(code **)PTR_DAT_00786804)();
    local_10 = CONCAT31(local_10._1_3_,6);
    FUN_00599008(uVar2,&local_14,0);
    FUN_00405330(param_5,local_8);
    uVar2 = (**(code **)PTR_DAT_00786804)();
    FUN_004054d4(param_4,uVar2,&local_8);
  }
  else if (param_2 == 0x4004) {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004077e0(PTR_PTR_007875e0,&local_1c);
    uVar2 = local_1c;
    local_14 = (**(code **)PTR_DAT_00786804)();
    local_10 = CONCAT31(local_10._1_3_,6);
    FUN_00599008(uVar2,&local_14,0);
    FUN_00405330(param_5,local_18);
    uVar2 = (**(code **)PTR_DAT_00787044)();
    FUN_004054d4(param_4,uVar2,&local_18);
  }
  else {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    if (param_2 == 0x4008) {
      puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_00786f24,&local_24);
      uVar2 = local_24;
      local_14 = (**(code **)PTR_DAT_00786804)();
      local_10 = CONCAT31(local_10._1_3_,6);
      FUN_00599008(uVar2,&local_14,0);
      FUN_00405330(param_5,local_20);
      uVar2 = (**(code **)PTR_DAT_00787044)();
      FUN_004054d4(param_4,uVar2,&local_20);
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005dbb79;
  puStack_34 = (undefined1 *)0x5dbb64;
  FUN_00405300(&local_24,4,puVar1);
  puStack_34 = (undefined1 *)0x5dbb71;
  FUN_00405300(&local_c,2);
  return;
}

