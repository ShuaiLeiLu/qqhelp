// rea decompile_all
// name: FUN_006f3ef0
// address: 0x6f3ef0
// body: available
// range: 0x6f3ef0-0x6f4034 inclusive
// range: 0x6f403f-0x6f4072 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f3f1a (push 0x6f4073 followed by fs-segment stack chaining); handler 0x6f4073 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f3f28 (push 0x6f4035 followed by fs-segment stack chaining); handler 0x6f4035 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f3ef0(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined1 local_88 [16];
  undefined1 local_78 [16];
  undefined1 local_68 [16];
  undefined1 local_58 [16];
  undefined1 local_48 [8];
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 auStack_e [10];
  
  uStack_20 = auStack_e + 10;
  puStack_2c = auStack_e + 10;
  iVar1 = 0x10;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  puVar2 = (undefined4 *)(in_stack_00000004 + -4);
  puStack_24 = &LAB_006f4073;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006f4035;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_38 = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x24);
  uStack_3c = *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x20);
  uStack_40 = 0x6f3f3f;
  FUN_0040d194(auStack_e + -10);
  local_38 = 0x6f3f4c;
  FUN_004055a4(auStack_e + -10,&DAT_006f408c);
  local_38 = 0x6f3f57;
  FUN_0041fb9c(auStack_e + -6,unaff_ESI);
  local_38 = 0x6f3f66;
  FUN_00640570(*puVar2,&DAT_006f409c,auStack_e + -6);
  local_38 = 0x6f3f72;
  FUN_0041f948(&local_28,*(undefined4 *)(in_stack_00000004 + -0x48),0xfc);
  local_38 = 0x6f3f81;
  FUN_00640570(*puVar2,s_LandID_006f40a8,&local_28);
  local_38 = 0x6f3f90;
  FUN_0041f948(&local_38,**(undefined4 **)(in_stack_00000004 + -0x3c),0xfc);
  local_38 = 0x6f3f9f;
  FUN_00640570(*puVar2,s_CropID_006f40b8,&local_38);
  local_38 = 0x6f3fac;
  FUN_0041f948(local_48,*(undefined4 *)(in_stack_00000004 + -0x38),0xfc);
  local_38 = 0x6f3fbb;
  FUN_00640570(*puVar2,s_OutPut_006f40c8,local_48);
  local_38 = 0x6f3fc8;
  FUN_0041f948(local_58,*(undefined4 *)(in_stack_00000004 + -0x34),0xfc);
  local_38 = 0x6f3fd7;
  FUN_00640570(*puVar2,s_NowNum_006f40d8,local_58);
  local_38 = 0x6f3fe2;
  FUN_0041fb9c(local_68,*(undefined4 *)(in_stack_00000004 + -0x30));
  local_38 = 0x6f3ff1;
  FUN_00640570(*puVar2,s_StolenList_006f40e8,local_68);
  local_38 = 0x6f3ffc;
  FUN_0041fb74(local_78);
  local_38 = 0x6f400b;
  FUN_00640570(*puVar2,s_HarvestTime_006f40fc,local_78);
  local_38 = 0x6f4019;
  FUN_0041fb74(local_88);
  local_38 = 0x6f402b;
  FUN_00640570(*puVar2,s_UpdateTime_006f4110,local_88);
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  uStack_20 = &LAB_006f407a;
  puStack_24 = (undefined1 *)0x6f4062;
  FUN_00405f54(local_88,PTR_DAT_00401160,7);
  puStack_24 = (undefined1 *)0x6f406a;
  FUN_004052dc(auStack_e + -10);
  puStack_24 = (undefined1 *)0x6f4072;
  FUN_0041b448(auStack_e + -6);
  return;
}

