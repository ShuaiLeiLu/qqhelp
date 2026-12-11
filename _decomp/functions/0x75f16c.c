// rea decompile_all
// name: FUN_0075f16c
// address: 0x75f16c
// body: available
// range: 0x75f16c-0x75f28d inclusive
// range: 0x75f298-0x75f31f inclusive
// range: 0x75f32a-0x75f34c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75f19c (push 0x75f34d followed by fs-segment stack chaining); handler 0x75f34d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75f1aa (push 0x75f320 followed by fs-segment stack chaining); handler 0x75f320 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75f215 (push 0x75f28e followed by fs-segment stack chaining); handler 0x75f28e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075f16c(int param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_50;
  undefined8 local_4c;
  undefined4 local_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_30 = (undefined1 *)0x75f191;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_34 = &LAB_0075f34d;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_0075f320;
  local_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_44;
  local_4c = (double)CONCAT44(0x75f1b8,(undefined1 *)local_4c);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00758294(local_c,&local_14);
  local_4c = (double)CONCAT44(0x75f1c8,(undefined1 *)local_4c);
  FUN_006cc8a8(PTR_DAT_006cc700,local_14,&local_1c);
  local_4c = (double)CONCAT44(0x75f1d3,(undefined1 *)local_4c);
  FUN_00405374(&local_14,local_1c);
  local_4c = (double)CONCAT44(0x75f1de,(undefined1 *)local_4c);
  FUN_00405374(&local_18,local_14);
  local_4c = (double)CONCAT44(0x75f1e8,(undefined1 *)local_4c);
  FUN_006cee98(PTR_DAT_006cc754);
  local_4c = (double)in_ST0;
  uStack_50 = 0x75f1fc;
  FUN_00410c68(s_HH_NN_SS__0075f364,&local_20);
  local_4c = (double)CONCAT44(0x75f20a,(undefined1 *)local_4c);
  FUN_004055e8(&local_14,local_20,local_14);
  local_4c._0_4_ = &LAB_0075f28e;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  if (local_10 == 0) {
    local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
    if (*(int *)PTR_DAT_0078692c != 0) {
      local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(*(int *)PTR_DAT_0078692c + 0x628) + 0x60))
                (*(int **)(*(int *)PTR_DAT_0078692c + 0x628),0,local_14);
    }
    *in_FS_OFFSET = uStack_50;
    *in_FS_OFFSET = local_44;
  }
  else {
    local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(*(int *)PTR_DAT_0078692c + 0x628) + 0x60))
              (*(int **)(*(int *)PTR_DAT_0078692c + 0x628),0,local_14);
    piVar1 = *(int **)(*(int *)(local_8 + 0x4dc) + 0x248);
    (**(code **)(*piVar1 + 0x60))(piVar1,0,local_14);
    puVar2 = local_4c._4_4_;
    *in_FS_OFFSET = uStack_50;
    local_4c = (double)CONCAT44(0x75f2a5,(undefined1 *)local_4c);
    FUN_006d29f8(PTR_DAT_006cc754,local_18,puVar2);
    local_4c = (double)CONCAT44(0x75f2b8,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4dc) + 0xdc))(*(int **)(local_8 + 0x4dc),0);
    local_4c = (double)CONCAT44(0x75f2c0,(undefined1 *)local_4c);
    uVar3 = FUN_0040559c(local_14);
    local_4c = (double)CONCAT44(0x75f2d3,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4dc) + 0xd8))(*(int **)(local_8 + 0x4dc),uVar3);
    local_4c = (double)CONCAT44(0x75f2ea,(undefined1 *)local_4c);
    FUN_00492d18(*(undefined4 *)(*(int *)(local_8 + 0x4dc) + 0x234),local_10);
    local_4c = (double)CONCAT44(0x75f2fd,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4dc) + 0xd8))(*(int **)(local_8 + 0x4dc),0);
    local_4c._4_4_ = (undefined1 *)0x75f316;
    FUN_00492d18(*(undefined4 *)(*(int *)(local_8 + 0x4dc) + 0x234),0xff0000);
    *in_FS_OFFSET = local_44;
  }
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0075f354;
  puStack_34 = (undefined1 *)0x75f344;
  FUN_00405300(&local_20,4,puVar2);
  puStack_34 = (undefined1 *)0x75f34c;
  FUN_004052dc(&local_c);
  return;
}

