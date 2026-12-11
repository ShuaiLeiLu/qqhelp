// rea decompile_all
// name: FUN_0074ba64
// address: 0x74ba64
// body: available
// range: 0x74ba64-0x74bb89 inclusive
// range: 0x74bb94-0x74bb9c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74ba83 (push 0x74bb8a followed by fs-segment stack chaining); handler 0x74bb8a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0074ba64(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  piVar4 = (int *)(param_4 + -4);
  local_8 = 0xffffffff;
  puStack_1c = &LAB_0074bb8a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_1 == 0) {
    iVar1 = FUN_00406858(*(undefined4 *)(*piVar4 + 0x638));
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        if (((0 < *(int *)(*(int *)(*piVar4 + 0x638) + 4 + iVar3 * 8)) &&
            (iVar2 = FUN_004058e0(&DAT_0074bba8,
                                  *(undefined4 *)
                                   (*(int *)(*(int *)(*piVar4 + 0x638) + iVar3 * 8) + 4)),
            iVar2 == 0)) &&
           (iVar2 = FUN_004058e0(&DAT_0074bbb8,
                                 *(undefined4 *)
                                  (*(int *)(*(int *)(*piVar4 + 0x638) + iVar3 * 8) + 4)), iVar2 == 0
           )) {
          local_8 = **(undefined4 **)(*(int *)(*piVar4 + 0x638) + iVar3 * 8);
          break;
        }
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  else if ((param_1 == 1) &&
          (puStack_18 = (undefined1 *)((int)register0x00000010 + -4),
          iVar1 = FUN_00406858(*(undefined4 *)(*piVar4 + 0x638)), -1 < iVar1 + -1)) {
    iVar3 = 0;
    do {
      if (((0 < *(int *)(*(int *)(*piVar4 + 0x638) + 4 + iVar3 * 8)) &&
          (iVar2 = FUN_004058e0(&DAT_0074bba8,
                                *(undefined4 *)(*(int *)(*(int *)(*piVar4 + 0x638) + iVar3 * 8) + 4)
                               ), 0 < iVar2)) &&
         (iVar2 = FUN_004058e0(&DAT_0074bbb8,
                               *(undefined4 *)(*(int *)(*(int *)(*piVar4 + 0x638) + iVar3 * 8) + 4))
         , iVar2 == 0)) {
        local_8 = **(undefined4 **)(*(int *)(*piVar4 + 0x638) + iVar3 * 8);
        break;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_20;
  return local_8;
}

