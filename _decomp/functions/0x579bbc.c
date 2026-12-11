// rea decompile_all
// name: FUN_00579bbc
// address: 0x579bbc
// body: available
// range: 0x579bbc-0x579c67 inclusive
// range: 0x579cc8-0x579d59 inclusive
// range: 0x579dc6-0x579de7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x579bea (push 0x579e1a followed by fs-segment stack chaining); handler 0x579e1a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x579c03 (push 0x579de8 followed by fs-segment stack chaining); handler 0x579de8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x579c3f (push 0x579c68 followed by fs-segment stack chaining); handler 0x579c68 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x579d31 (push 0x579d5a followed by fs-segment stack chaining); handler 0x579d5a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00579bbc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *in_FS_OFFSET;
  int iStack_14c;
  undefined1 *puStack_148;
  undefined1 *puStack_144;
  int local_140;
  undefined1 *puStack_13c;
  undefined1 *puStack_138;
  int iStack_134;
  undefined1 *puStack_130;
  undefined1 *puStack_12c;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_12c = local_8 + 4;
  puStack_130 = &LAB_00579e1a;
  iStack_134 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_134;
  puStack_138 = (undefined1 *)0x579bf8;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 8));
  puStack_13c = &LAB_00579de8;
  local_140 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_140;
  puStack_144 = (undefined1 *)0x579c0e;
  puStack_138 = local_8 + 4;
  FUN_0057a0d4(param_1);
  local_c = *(int *)(*(int *)(param_1 + 0x40) + 8);
  if (local_c < *(int *)(param_1 + 0x4c)) {
    iVar4 = *(int *)(param_1 + 0x4c) + -1;
    if (local_c <= iVar4) {
      local_c = (iVar4 - local_c) + 1;
      do {
        puStack_148 = &LAB_00579c68;
        iStack_14c = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_14c;
        puStack_144 = local_8 + 4;
        uVar2 = FUN_0057a1fc(PTR_PTR_00579528,1,param_1);
        FUN_00428b94(*(undefined4 *)(param_1 + 0x40),uVar2);
        *in_FS_OFFSET = iStack_14c;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  else if (local_c < *(int *)(param_1 + 0x48)) {
    iVar4 = 0;
    if (-1 < local_c + -1) {
      iVar5 = 0;
      do {
        puStack_144 = (undefined1 *)0x579cfc;
        iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x40),iVar5);
        if ((*(char *)(iVar3 + 0x54) == '\x01') || (*(char *)(iVar3 + 0x54) == '\x06')) {
          iVar4 = iVar4 + 1;
        }
        iVar5 = iVar5 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
    local_c = *(int *)(*(int *)(param_1 + 0x18) + 8) - iVar4;
    if (-1 < local_c + -1) {
      do {
        puStack_148 = &LAB_00579d5a;
        iStack_14c = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_14c;
        puStack_144 = local_8 + 4;
        uVar2 = FUN_0057a1fc(PTR_PTR_00579528,1,param_1);
        FUN_00428b94(*(undefined4 *)(param_1 + 0x40),uVar2);
        *in_FS_OFFSET = iStack_14c;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  puVar1 = puStack_138;
  *in_FS_OFFSET = local_140;
  puStack_138 = &LAB_00579def;
  puStack_13c = (undefined1 *)0x579de7;
  FUN_004ae1e8(*(undefined4 *)(param_1 + 8),local_140,puVar1);
  return;
}

