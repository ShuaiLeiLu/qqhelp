// rea decompile_all
// name: FUN_005cc7d8
// address: 0x5cc7d8
// body: available
// range: 0x5cc7d8-0x5cc902 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cc7f7 (push 0x5cc926 followed by fs-segment stack chaining); handler 0x5cc926 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cc810 (push 0x5cc903 followed by fs-segment stack chaining); handler 0x5cc903 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cc7d8(int *param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_2c = &LAB_005cc926;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x5cc802;
  local_c = param_3;
  local_8 = param_1;
  uVar1 = (**(code **)(*param_1 + 0x10))();
  puStack_38 = &LAB_005cc903;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  if (param_5 == 0) {
    if (param_4 == 0) goto LAB_005cc8e7;
  }
  else if (param_5 < 1) goto LAB_005cc8e7;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406a34(&local_10,PTR_DAT_005952f4,1,0x800);
  do {
    uVar2 = FUN_0059862c();
    uVar3 = FUN_00599d70(param_2,&local_10,0,uVar2,extraout_EDX);
    if (extraout_EDX_00 == 0) {
      if (uVar3 == 0) break;
    }
    else if (extraout_EDX_00 < 0) break;
    if (extraout_EDX_00 == 0) {
      if (uVar3 < 0x800) {
LAB_005cc88f:
        FUN_00406a34(&local_10,PTR_DAT_005952f4,1,uVar3);
        FUN_005cc960(local_8,uVar1,local_10);
        break;
      }
    }
    else if (extraout_EDX_00 < 0) goto LAB_005cc88f;
    FUN_005cc960(local_8,uVar1,local_10);
    bVar4 = param_4 < uVar3;
    param_4 = param_4 - uVar3;
    param_5 = (param_5 - extraout_EDX_00) - (uint)bVar4;
  } while ((param_5 != 0) || (param_4 != 0));
LAB_005cc8e7:
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_005cc90a;
  puStack_38 = (undefined1 *)0x5cc902;
  FUN_005cc7bc(local_8,uVar1,local_c);
  return;
}

