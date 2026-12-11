// rea decompile_all
// name: FUN_00760760
// address: 0x760760
// body: available
// range: 0x760760-0x760881 inclusive
// range: 0x76088c-0x760913 inclusive
// range: 0x76091e-0x760940 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x760790 (push 0x760941 followed by fs-segment stack chaining); handler 0x760941 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76079e (push 0x760914 followed by fs-segment stack chaining); handler 0x760914 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x760809 (push 0x760882 followed by fs-segment stack chaining); handler 0x760882 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00760760(int param_1,undefined4 param_2,int param_3)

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
  puStack_30 = (undefined1 *)0x760785;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_34 = &LAB_00760941;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_00760914;
  local_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_44;
  local_4c = (double)CONCAT44(0x7607ac,(undefined1 *)local_4c);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00758294(local_c,&local_14);
  local_4c = (double)CONCAT44(0x7607bc,(undefined1 *)local_4c);
  FUN_006cc8a8(PTR_DAT_006cc700,local_14,&local_1c);
  local_4c = (double)CONCAT44(0x7607c7,(undefined1 *)local_4c);
  FUN_00405374(&local_14,local_1c);
  local_4c = (double)CONCAT44(0x7607d2,(undefined1 *)local_4c);
  FUN_00405374(&local_18,local_14);
  local_4c = (double)CONCAT44(0x7607dc,(undefined1 *)local_4c);
  FUN_006cee98(PTR_DAT_006cc754);
  local_4c = (double)in_ST0;
  uStack_50 = 0x7607f0;
  FUN_00410c68(s_HH_NN_SS__00760958,&local_20);
  local_4c = (double)CONCAT44(0x7607fe,(undefined1 *)local_4c);
  FUN_004055e8(&local_14,local_20,local_14);
  local_4c._0_4_ = &LAB_00760882;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  if (local_10 == 0) {
    local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
    if (*(int *)PTR_DAT_00786c48 != 0) {
      local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1c0) + 0x60))
                (*(int **)(*(int *)PTR_DAT_00786c48 + 0x1c0),0,local_14);
    }
    *in_FS_OFFSET = uStack_50;
    *in_FS_OFFSET = local_44;
  }
  else {
    local_4c._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1c0) + 0x60))
              (*(int **)(*(int *)PTR_DAT_00786c48 + 0x1c0),0,local_14);
    piVar1 = *(int **)(*(int *)(local_8 + 0x4e0) + 0x248);
    (**(code **)(*piVar1 + 0x60))(piVar1,0,local_14);
    puVar2 = local_4c._4_4_;
    *in_FS_OFFSET = uStack_50;
    local_4c = (double)CONCAT44(0x760899,(undefined1 *)local_4c);
    FUN_006e24a0(PTR_DAT_006cc7a8,local_18,puVar2);
    local_4c = (double)CONCAT44(0x7608ac,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4e0) + 0xdc))(*(int **)(local_8 + 0x4e0),0);
    local_4c = (double)CONCAT44(0x7608b4,(undefined1 *)local_4c);
    uVar3 = FUN_0040559c(local_14);
    local_4c = (double)CONCAT44(0x7608c7,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4e0) + 0xd8))(*(int **)(local_8 + 0x4e0),uVar3);
    local_4c = (double)CONCAT44(0x7608de,(undefined1 *)local_4c);
    FUN_00492d18(*(undefined4 *)(*(int *)(local_8 + 0x4e0) + 0x234),local_10);
    local_4c = (double)CONCAT44(0x7608f1,(undefined1 *)local_4c);
    (**(code **)(**(int **)(local_8 + 0x4e0) + 0xd8))(*(int **)(local_8 + 0x4e0),0);
    local_4c._4_4_ = (undefined1 *)0x76090a;
    FUN_00492d18(*(undefined4 *)(*(int *)(local_8 + 0x4e0) + 0x234),0xff0000);
    *in_FS_OFFSET = local_44;
  }
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00760948;
  puStack_34 = (undefined1 *)0x760938;
  FUN_00405300(&local_20,4,puVar2);
  puStack_34 = (undefined1 *)0x760940;
  FUN_004052dc(&local_c);
  return;
}

