// rea decompile_all
// name: FUN_006f5064
// address: 0x6f5064
// body: available
// range: 0x6f5064-0x6f5211 inclusive
// range: 0x6f521c-0x6f523f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f508d (push 0x6f5240 followed by fs-segment stack chaining); handler 0x6f5240 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f509b (push 0x6f5212 followed by fs-segment stack chaining); handler 0x6f5212 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f5064(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined1 local_c4 [16];
  undefined1 local_b4 [16];
  undefined1 local_a4 [16];
  undefined1 local_94 [16];
  undefined1 local_84 [16];
  undefined1 local_74 [16];
  undefined1 local_64 [16];
  undefined1 local_54 [16];
  undefined1 local_44 [8];
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  
  uStack_1c = local_44 + 0x40;
  puStack_28 = local_44 + 0x40;
  iVar1 = 0x18;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  puVar2 = (undefined4 *)(in_stack_00000004 + -4);
  puStack_20 = &LAB_006f5240;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_006f5212;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_34 = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x24);
  uStack_38 = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x20);
  uStack_3c = 0x6f50b4;
  FUN_0041fa64(local_44 + 0x30);
  local_34 = 0x6f50c3;
  FUN_00640570(*puVar2,&DAT_006f5258,local_44 + 0x30);
  local_34 = 0x6f50cf;
  FUN_0041f948(&local_24,*(undefined4 *)(in_stack_00000004 + -0x70),0xfc);
  local_34 = 0x6f50de;
  FUN_00640570(*puVar2,s_LandID_006f5264,&local_24);
  local_34 = 0x6f50eb;
  FUN_0041f948(&local_34,*(undefined4 *)(in_stack_00000004 + -0x6c),0xfc);
  local_34 = 0x6f50fa;
  FUN_00640570(*puVar2,s_CropID_006f5274,&local_34);
  local_34 = 0x6f5107;
  FUN_0041f948(local_44,*(undefined4 *)(in_stack_00000004 + -0x60),0xfc);
  local_34 = 0x6f5116;
  FUN_00640570(*puVar2,s_NowHarvestNum_006f5284,local_44);
  local_34 = 0x6f5123;
  FUN_0041f948(local_54,*(undefined4 *)(in_stack_00000004 + -0x5c),0xfc);
  local_34 = 0x6f5132;
  FUN_00640570(*puVar2,s_IsRed_006f529c,local_54);
  local_34 = 0x6f513f;
  FUN_0041f948(local_64,*(undefined4 *)(in_stack_00000004 + -0x44),0xfc);
  local_34 = 0x6f514e;
  FUN_00640570(*puVar2,s_Status_006f52ac,local_64);
  local_34 = 0x6f515b;
  FUN_0041f948(local_74,*(undefined4 *)(in_stack_00000004 + -0x40),0xfc);
  local_34 = 0x6f516a;
  FUN_00640570(*puVar2,s_OutPut_006f52bc,local_74);
  local_34 = 0x6f5177;
  FUN_0041f948(local_84,*(undefined4 *)(in_stack_00000004 + -0x3c),0xfc);
  local_34 = 0x6f5186;
  FUN_00640570(*puVar2,s_NowNum_006f52cc,local_84);
  local_34 = 0x6f5196;
  FUN_0041f948(local_94,*(undefined4 *)(in_stack_00000004 + -0x38),0xfc);
  local_34 = 0x6f51a8;
  FUN_00640570(*puVar2,s_KeepNum_006f52dc,local_94);
  local_34 = 0x6f51b6;
  FUN_0041fb9c(local_a4,*(undefined4 *)(in_stack_00000004 + -0x34));
  local_34 = 0x6f51c8;
  FUN_00640570(*puVar2,s_StolenList_006f52ec,local_a4);
  local_34 = 0x6f51d6;
  FUN_0041fb74(local_b4);
  local_34 = 0x6f51e8;
  FUN_00640570(*puVar2,s_HarvestTime_006f5300,local_b4);
  local_34 = 0x6f51f6;
  FUN_0041fb74(local_c4);
  local_34 = 0x6f5208;
  FUN_00640570(*puVar2,s_UpdateTime_006f5314,local_c4);
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = local_24;
  uStack_1c = &LAB_006f5247;
  puStack_20 = (undefined1 *)0x6f523f;
  FUN_00405f54(local_c4,PTR_DAT_00401160,0xc);
  return;
}

