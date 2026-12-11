// rea decompile_all
// name: FUN_006ea534
// address: 0x6ea534
// body: available
// range: 0x6ea534-0x6ea6ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea558 (push 0x6ea74b followed by fs-segment stack chaining); handler 0x6ea74b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea566 (push 0x6ea71e followed by fs-segment stack chaining); handler 0x6ea71e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea57c (push 0x6ea70d followed by fs-segment stack chaining); handler 0x6ea70d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea5cf (push 0x6ea6f0 followed by fs-segment stack chaining); handler 0x6ea6f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x6ea678 to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ea534(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  LPCSTR pCVar3;
  undefined4 *in_FS_OFFSET;
  DWORD DVar4;
  undefined4 uVar5;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = (undefined1 *)0x6ea54d;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_30 = &LAB_006ea74b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006ea71e;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x6ea56e;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = FUN_0061d548();
  puStack_48 = &LAB_006ea70d;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x6ea58d;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(local_c + 0x38,local_8);
  puStack_50 = (undefined1 *)0x6ea59e;
  FUN_00405330(local_c + 0x4c,DAT_0078dab8);
  *(undefined4 *)(local_c + 0x50) = DAT_0078dabc;
  puStack_50 = (undefined1 *)0x6ea5b2;
  FUN_0061e394(local_c);
  puStack_50 = (undefined1 *)0x6ea5be;
  uVar2 = FUN_0040437c(PTR_PTR_00426a34,1);
  *(undefined4 *)(param_4 + -0x10) = uVar2;
  puStack_54 = &LAB_006ea6f0;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042bae8(*(undefined4 *)(local_c + 0x1c));
  FUN_0042c2c4(*(undefined4 *)(param_4 + -0x10),*(undefined4 *)(local_c + 0x1c));
  uVar5 = DAT_0078db9c;
  FUN_006e95fc(*(undefined4 *)(param_4 + -4),8,&local_10,&DAT_006ea764);
  uVar2 = local_10;
  FUN_0040565c(param_4 + -0x14,3);
  cVar1 = FUN_0040d7ec(*(undefined4 *)(param_4 + -8));
  if (cVar1 != '\0') {
    FUN_004055e8(&local_14,*(undefined4 *)(param_4 + -0x14),s__uTMP_006ea774);
    cVar1 = FUN_0040da1c(*(undefined4 *)(param_4 + -8),local_14);
    if (cVar1 == '\0') {
      FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,&LAB_006ea784,&DAT_006ea77c,0x40040);
                    /* WARNING: Subroutine does not return */
      ExitProcess(0);
    }
    DVar4 = 0x100;
    FUN_004055e8(&local_18,*(undefined4 *)(param_4 + -0x14),s__uTMP_006ea774);
    pCVar3 = (LPCSTR)FUN_0040579c(local_18);
    SetFileAttributesA(pCVar3,DVar4);
    DVar4 = 2;
    FUN_004055e8(&local_1c,*(undefined4 *)(param_4 + -0x14),s__uTMP_006ea774);
    pCVar3 = (LPCSTR)FUN_0040579c(local_1c);
    SetFileAttributesA(pCVar3,DVar4);
  }
  FUN_0042c228(*(undefined4 *)(param_4 + -0x10),*(undefined4 *)(param_4 + -8));
  *in_FS_OFFSET = uVar2;
  FUN_004043ac(*(undefined4 *)(param_4 + -0x10),uVar2,uVar5,&LAB_006ea6f7);
  return;
}

