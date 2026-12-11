// rea decompile_all
// name: FUN_00655740
// address: 0x655740
// body: available
// range: 0x655740-0x655819 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00655740(int param_1,undefined4 param_2,undefined4 *param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *local_10;
  
  FUN_00655150(*(undefined4 *)(param_1 + 4),param_2);
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xc));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      FUN_004043ac(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar4 * 4));
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_00406a34(param_1 + 8,PTR_DAT_006543c4,1,param_4 + 1);
  FUN_00406a34(param_1 + 0xc,PTR_DAT_006543ec,1,param_4 + 1);
  if (-1 < param_4) {
    param_4 = param_4 + 1;
    iVar2 = 0;
    local_10 = param_3;
    do {
      iVar4 = *(int *)(param_1 + 8);
      *(undefined4 *)(iVar4 + iVar2 * 4) = *local_10;
      uVar3 = FUN_006549a0(PTR_DAT_006542d8,CONCAT31((int3)((uint)iVar4 >> 8),1));
      *(undefined4 *)(*(int *)(param_1 + 0xc) + iVar2 * 4) = uVar3;
      FUN_00654b88(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar2 * 4),param_2,
                   *(undefined4 *)(*(int *)(param_1 + 8) + iVar2 * 4),1);
      cVar1 = FUN_00655718(param_1,iVar2);
      if (cVar1 == '\0') {
        *(undefined1 *)(*(int *)(*(int *)(param_1 + 0xc) + iVar2 * 4) + 4) = 0;
      }
      iVar2 = iVar2 + 1;
      local_10 = local_10 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return;
}

