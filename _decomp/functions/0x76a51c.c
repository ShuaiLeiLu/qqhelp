// rea decompile_all
// name: FUN_0076a51c
// address: 0x76a51c
// body: available
// range: 0x76a51c-0x76a5d8 inclusive
// range: 0x76a5e3-0x76a603 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76a537 (push 0x76a604 followed by fs-segment stack chaining); handler 0x76a604 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76a549 (push 0x76a5d9 followed by fs-segment stack chaining); handler 0x76a5d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076a51c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int *local_18;
  int *local_14;
  int *local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  local_18 = (int *)0x0;
  puStack_2c = &LAB_0076a604;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_c = 0;
  puStack_38 = &LAB_0076a5d9;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_1;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0076a61c,&local_10);
  iVar1 = (**(code **)(*local_10 + 0x90))();
  iVar1 = *(int *)(iVar1 + 8);
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x24))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0076a61c,&local_18);
      uVar2 = (**(code **)(*local_18 + 0x90))();
      FUN_005ecadc(uVar2,iVar4,&local_14);
      iVar3 = (**(code **)(*local_14 + 0x34))(local_14,&DAT_0076a634);
      if (local_8 >> 0x1f == extraout_EDX && local_8 == iVar3) {
        uStack_c = CONCAT13(1,(undefined3)uStack_c);
        break;
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_3c;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0076a60b;
  puStack_2c = (undefined1 *)0x76a603;
  FUN_00405f54(&local_18,PTR_DAT_005e53f8,3);
  return;
}

