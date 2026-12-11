// rea decompile_all
// name: FUN_005a0138
// address: 0x5a0138
// body: available
// range: 0x5a0138-0x5a0240 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a01c7 (push 0x5a0241 followed by fs-segment stack chaining); handler 0x5a0241 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a0138(int *param_1,undefined4 param_2,byte param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 *puStack_40;
  int *piStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  if (1 < param_3) {
    piStack_3c = (int *)0x5a0158;
    FUN_005a2f58(param_1);
  }
  piStack_3c = (int *)0x5a0167;
  FUN_00403aac(&local_2c,0x20,0);
  local_28 = *(undefined4 *)(PTR_DAT_00787014 + (uint)param_3 * 4);
  local_24 = 1;
  local_2c = 4;
  local_c = 0;
  piStack_3c = &local_c;
  puStack_40 = &local_2c;
  uStack_44 = 0;
  uStack_48 = 0x5a019c;
  uStack_48 = FUN_0040579c(local_8);
  puStack_4c = (undefined1 *)0x5a01a6;
  iVar1 = (**(code **)PTR_DAT_00787360)();
  if (iVar1 != 0) {
    puStack_4c = (undefined1 *)0x5a01b3;
    uVar2 = FUN_0059dd54(iVar1);
    puStack_4c = (undefined1 *)0x5a01bc;
    (**(code **)(*param_1 + 0x4c))(param_1,uVar2);
  }
  puStack_50 = &LAB_005a0241;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405928(param_4,0x401);
  uVar9 = 4;
  uVar8 = 0;
  uVar7 = 0;
  uVar6 = 0x401;
  uVar3 = FUN_0040579c(*param_4);
  uVar2 = *(undefined4 *)(local_c + 0x10);
  uVar5 = *(undefined4 *)(local_c + 0x18);
  iVar1 = (**(code **)PTR_DAT_00786d18)();
  if (iVar1 != 0) {
    uVar4 = FUN_0059dd54(iVar1);
    (**(code **)(*param_1 + 0x4c))(param_1,uVar4,*param_1,uVar5,uVar2,uVar3,uVar6,uVar7,uVar8,uVar9)
    ;
  }
  uVar2 = FUN_0040579c(*param_4);
  FUN_004054d4(param_4,uVar2);
  *in_FS_OFFSET = uVar5;
  (**(code **)PTR_DAT_00786d38)(*(code **)PTR_DAT_00786d38,uVar5,uVar3,local_c,&LAB_005a0248);
  return;
}

