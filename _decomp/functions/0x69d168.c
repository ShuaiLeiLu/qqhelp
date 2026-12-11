// rea decompile_all
// name: FUN_0069d168
// address: 0x69d168
// body: available
// range: 0x69d168-0x69d32c inclusive
// range: 0x69d337-0x69d36d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d192 (push 0x69d36e followed by fs-segment stack chaining); handler 0x69d36e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d1a0 (push 0x69d32d followed by fs-segment stack chaining); handler 0x69d32d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069d168(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *in_FS_OFFSET;
  int in_stack_00000004;
  undefined1 local_a8 [16];
  undefined1 local_98 [16];
  undefined1 local_88 [16];
  undefined1 local_78 [16];
  undefined1 local_68 [16];
  undefined1 local_58 [16];
  undefined1 local_48 [8];
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  int iStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  int local_28;
  undefined1 *local_24;
  undefined1 *puStack_20;
  undefined1 auStack_e [10];
  
  puStack_20 = auStack_e + 10;
  puStack_2c = auStack_e + 10;
  iVar1 = 0x14;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  puVar2 = (undefined4 *)(in_stack_00000004 + -4);
  local_24 = &LAB_0069d36e;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = &LAB_0069d32d;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_38 = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x24);
  uStack_3c = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x20);
  uStack_40 = 0x69d1b9;
  FUN_0041fa64(auStack_e + -6);
  local_38 = 0x69d1c8;
  FUN_00640570(*puVar2,&DAT_0069d384,auStack_e + -6);
  local_38 = 0x69d1e3;
  FUN_004034a0();
  local_28 = (*(byte *)(in_stack_00000004 + -0x50) + 100) * 100000;
  local_38 = 0x69d200;
  FUN_0041fb60(&local_24);
  local_38 = 0x69d20f;
  FUN_00640570(*puVar2,&DAT_0069d390,&local_24);
  if (*(char *)(in_stack_00000004 + -0x40) == '\0') {
    local_38 = 0x69d24a;
    FUN_0041f948(local_48,**(undefined4 **)(in_stack_00000004 + -0x4c),0xfc);
    local_38 = 0x69d259;
    FUN_00640570(*puVar2,s_AnimalID_0069d39c,local_48);
  }
  else {
    local_38 = 0x69d22a;
    FUN_0041f948(&local_38,**(int **)(in_stack_00000004 + -0x4c) + 100000,0xfc);
    local_38 = 0x69d239;
    FUN_00640570(*puVar2,s_AnimalID_0069d39c,&local_38);
  }
  local_38 = 0x69d268;
  FUN_0041f948(local_58,*(undefined1 *)(in_stack_00000004 + -0x48),1);
  local_38 = 0x69d277;
  FUN_00640570(*puVar2,s_NowStatus_0069d3b0,local_58);
  local_38 = 0x69d286;
  FUN_0041f948(local_68,*(undefined1 *)(in_stack_00000004 + -0x47),1);
  local_38 = 0x69d295;
  FUN_00640570(*puVar2,s_NextStatus_0069d3c4,local_68);
  local_38 = 0x69d2a5;
  iVar1 = FUN_004058e0(&DAT_0069d3d8,*(undefined4 *)(*(int *)(in_stack_00000004 + -0x4c) + 0x2c));
  if (iVar1 < 1) {
    local_38 = 0x69d2d1;
    FUN_0041fb38(local_88,0);
    local_38 = 0x69d2e3;
    FUN_00640570(*puVar2,s_HouseType_0069d3e4,local_88);
  }
  else {
    local_38 = 0x69d2b3;
    FUN_0041fb38(local_78,1);
    local_38 = 0x69d2c2;
    FUN_00640570(*puVar2,s_HouseType_0069d3e4,local_78);
  }
  local_38 = 0x69d2f1;
  FUN_0041fb74(local_98);
  local_38 = 0x69d303;
  FUN_00640570(*puVar2,s_HarvestTime_0069d3f8,local_98);
  local_38 = 0x69d311;
  FUN_0041fb74(local_a8);
  local_38 = 0x69d323;
  FUN_00640570(*puVar2,s_UpdateTime_0069d40c,local_a8);
  *in_FS_OFFSET = iStack_34;
  *in_FS_OFFSET = local_28;
  puStack_20 = &LAB_0069d375;
  local_24 = (undefined1 *)0x69d35a;
  FUN_00405f54(local_a8,PTR_DAT_00401160,8);
  local_24 = (undefined1 *)0x69d36d;
  FUN_00405f54(&local_24,PTR_DAT_00401160,2);
  return;
}

