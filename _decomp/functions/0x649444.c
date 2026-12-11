// rea decompile_all
// name: FUN_00649444
// address: 0x649444
// body: available
// range: 0x649444-0x64955f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64947d (push 0x649560 followed by fs-segment stack chaining); handler 0x649560 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00649444(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  int *piVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined4 *puVar8;
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [16];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 local_2c [32];
  int *local_c;
  undefined4 local_8;
  
  local_54 = 0;
  local_50 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_c = (int *)0x0;
  puStack_5c = (undefined1 *)0x649472;
  FUN_00405e38(local_2c,PTR_DAT_004256c4);
  puStack_60 = &LAB_00649560;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_5c = local_2c + 0x28;
  FUN_0041f7d0(&local_50,*(int *)(param_4 + -8) + 0x78);
  FUN_00407344(&local_c,local_50,&DAT_0064956c);
  FUN_00403aac(local_4c,0x10,0);
  (**(code **)(*local_c + 0x14))();
  FUN_004b3354();
  uVar10 = 0;
  puVar9 = local_2c;
  puVar8 = &local_3c;
  puVar7 = local_4c;
  uVar6 = 2;
  uVar5 = 0x400;
  piVar2 = local_c;
  puVar4 = PTR_DAT_007865e8;
  iVar1 = (**(code **)(*local_c + 0x18))();
  uVar3 = local_8;
  if (iVar1 != 0) {
    FUN_004b4104(iVar1,local_2c);
    uVar3 = local_8;
  }
  FUN_0041f7d0(&local_54,&local_3c);
  FUN_00407344(param_1,local_54,&LAB_0064957c,piVar2,uVar3,puVar4,uVar5,uVar6,puVar7,puVar8,puVar9,
               uVar10);
  *in_FS_OFFSET = piVar2;
  FUN_00405f54(&local_54,PTR_DAT_004011f4,2,&LAB_00649567);
  FUN_0041b448(&local_3c);
  FUN_00405f08(local_2c,PTR_DAT_004256c4);
  FUN_00407300(&local_c);
  return;
}

