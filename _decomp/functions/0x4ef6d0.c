// rea decompile_all
// name: FUN_004ef6d0
// address: 0x4ef6d0
// body: available
// range: 0x4ef6d0-0x4ef74f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004ef6d0(int param_1,undefined4 *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined1 local_20 [16];
  
  local_28 = *param_2;
  uStack_24 = param_2[1];
  iVar2 = FUN_0049afdc(*(undefined4 *)(param_1 + 0x78));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      FUN_004ef6bc(param_1,iVar4,local_20);
      cVar1 = FUN_00407b88(local_20,&local_28);
      if (cVar1 != '\0') {
        uVar3 = FUN_0049afc4(*(undefined4 *)(param_1 + 0x78),iVar4);
        cVar1 = FUN_00404544(uVar3,DAT_007750d8);
        if (cVar1 == '\0') {
          return -1;
        }
        iVar2 = FUN_0049afc4(*(undefined4 *)(param_1 + 0x78),iVar4);
        if (*(byte *)(iVar2 + 0x17d) < 3) {
          return iVar4;
        }
        return -1;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return -1;
}

