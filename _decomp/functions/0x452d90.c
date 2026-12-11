// rea decompile_all
// name: FUN_00452d90
// address: 0x452d90
// body: available
// range: 0x452d90-0x452f40 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452dc3 (push 0x452f41 followed by fs-segment stack chaining); handler 0x452f41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00452d90(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int *in_FS_OFFSET;
  undefined4 *puVar7;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined1 local_64;
  undefined *local_60;
  undefined1 local_5c;
  undefined4 local_58;
  undefined1 local_54;
  undefined4 local_50;
  undefined1 local_4c;
  undefined *local_48;
  undefined1 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  undefined *local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_88 = (undefined1 *)((int)register0x00000010 + -4);
  local_74 = 0;
  local_78 = 0;
  local_20 = 0;
  local_18 = 0;
  local_1c = 0;
  local_14 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_8c = &LAB_00452f41;
  puStack_90 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_90;
  local_8 = param_2;
  FUN_0040598c(0x2d,0x1b,&local_14);
  FUN_004055e8(&local_c,local_14,&DAT_00452f58);
  iVar3 = FUN_004328ec(param_1);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      uVar4 = FUN_004328c0(param_1,iVar6);
      cVar2 = FUN_00404544(uVar4,PTR_PTR_00446838);
      if (cVar2 != '\0') {
        uVar4 = local_10;
        uVar5 = FUN_004328c0(param_1,iVar6);
        FUN_0045a1b0(uVar5,&local_18);
        FUN_0040598c(0x20,3,&local_1c,local_18,uVar4);
        FUN_0040565c(&local_10,3);
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar7 = &local_20;
  FUN_00413aa4(local_10,&DAT_00452f68,0,puVar7,DAT_00452f5c);
  FUN_00405374(&local_10,local_20);
  local_70 = local_c;
  local_6c = 0xb;
  uVar4 = local_8;
  FUN_0045a1b0(param_1,&local_74);
  local_68 = local_74;
  local_64 = 0xb;
  local_60 = &DAT_00452f58;
  local_5c = 0xb;
  local_58 = local_c;
  local_54 = 0xb;
  FUN_0045a1b0(*(undefined4 *)(param_1 + 0x2f8),&local_78);
  local_50 = local_78;
  local_4c = 0xb;
  local_48 = &DAT_00452f58;
  local_44 = 0xb;
  local_40 = local_c;
  local_3c = 0xb;
  local_38 = local_10;
  local_34 = 0xb;
  local_30 = &DAT_00452f58;
  local_2c = 0xb;
  local_28 = local_c;
  local_24 = 0xb;
  FUN_0040e878(s__s_s_s_s_s_s_s_s_s_s_00452f74,&local_70,9,uVar4);
  puVar1 = puStack_90;
  *in_FS_OFFSET = (int)puVar7;
  puStack_90 = &LAB_00452f48;
  FUN_00405300(&local_78,2,puVar1);
  FUN_00405300(&local_20,2);
  FUN_004052dc(&local_18);
  FUN_00405300(&local_14,3);
  return;
}

