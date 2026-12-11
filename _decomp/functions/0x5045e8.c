// rea decompile_all
// name: FUN_005045e8
// address: 0x5045e8
// body: available
// range: 0x5045e8-0x50469c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005045e8(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int local_20;
  int local_1c;
  undefined1 local_18 [8];
  
  FUN_00407b80(*(undefined4 *)(*(int *)(param_2 + 8) + 0x28),
               *(undefined4 *)(*(int *)(param_2 + 8) + 0x2c),local_18);
  iVar1 = FUN_00505450(param_1,local_18);
  if (iVar1 != -1) {
    iVar2 = FUN_00490fa4(param_1,iVar1);
    if (*(int *)(iVar2 + 0x80) != 0) {
      FUN_00459cc8(param_1,*(int *)(param_2 + 8) + 0x28,&local_20);
      uVar3 = GetSystemMetrics(0xd);
      iVar2 = (int)uVar3 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar3 & 1) != 0);
      }
      local_20 = local_20 + iVar2;
      uVar3 = GetSystemMetrics(0xe);
      iVar2 = (int)uVar3 >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((uVar3 & 1) != 0);
      }
      local_1c = local_1c + iVar2;
      iVar2 = *(int *)(param_2 + 8);
      *(int *)(iVar2 + 8) = local_20;
      *(int *)(iVar2 + 0xc) = local_1c;
      iVar1 = FUN_00490fa4(param_1,iVar1);
      FUN_00405330(*(int *)(param_2 + 8) + 0x38,*(undefined4 *)(iVar1 + 0x80));
      *(undefined4 *)(param_2 + 0xc) = 0;
      return;
    }
  }
  FUN_0045c528(param_1,param_2);
  return;
}

