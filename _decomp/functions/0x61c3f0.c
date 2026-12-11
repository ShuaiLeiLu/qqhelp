// rea decompile_all
// name: FUN_0061c3f0
// address: 0x61c3f0
// body: available
// range: 0x61c3f0-0x61c4de inclusive
// range: 0x61c510-0x61c519 inclusive
// range: 0x61c532-0x61c547 inclusive
// range: 0x61c54f-0x61c564 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c410 (push 0x61c565 followed by fs-segment stack chaining); handler 0x61c565 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c451 (push 0x61c548 followed by fs-segment stack chaining); handler 0x61c548 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c48e (push 0x61c51a followed by fs-segment stack chaining); handler 0x61c51a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61c4ae (push 0x61c4df followed by fs-segment stack chaining); handler 0x61c4df lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061c3f0(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  SIZE_T dwBytes;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_58;
  undefined4 uStack_4c;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  LPVOID local_14;
  HGLOBAL local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_0061c565;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_34 = 0x61c41a;
  local_8 = param_3;
  cVar2 = (**(code **)(*param_1 + 0x1c))();
  puVar1 = puStack_28;
  if (cVar2 != '\0') {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = &LAB_0061c56c;
    puStack_2c = (undefined1 *)0x61c564;
    FUN_004052dc(&local_18,uStack_30,puVar1);
    return;
  }
  uStack_34 = param_4;
  puStack_38 = (undefined1 *)0x61c42d;
  piVar3 = (int *)FUN_0061b8a0(param_1);
  puStack_38 = (undefined1 *)0x61c437;
  (**(code **)(*piVar3 + 0x60))(piVar3,param_2,local_8);
  puStack_38 = (undefined1 *)0x61c443;
  local_c = (undefined4 *)FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_3c = &LAB_0061c548;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_1 + 0x58))(param_1,local_c);
  uStack_4c = 0x61c46a;
  FUN_0042bae8(local_c);
  dwBytes = (**(code **)*local_c)();
  uStack_4c = 0x61c480;
  local_10 = GlobalAlloc((uint)*(ushort *)PTR_DAT_007873a4,dwBytes);
  puVar1 = puStack_38;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  if (local_10 == (HGLOBAL)0x0) {
    *in_FS_OFFSET = uStack_4c;
    *in_FS_OFFSET = uStack_40;
    puStack_38 = (undefined1 *)0x61c54f;
    puStack_3c = (undefined1 *)0x61c547;
    FUN_004043ac(local_c,uStack_40,puVar1);
    return;
  }
  local_14 = GlobalLock(local_10);
  uStackY_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_58;
  uVar4 = (**(code **)*local_c)();
  FUN_00403188(local_c[1],local_14,uVar4);
  *in_FS_OFFSET = uStackY_58;
  uStackY_58 = 0x61c4de;
  GlobalUnlock(local_10);
  return;
}

