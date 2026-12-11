// rea decompile_all
// name: FUN_004b9b54
// address: 0x4b9b54
// body: available
// range: 0x4b9b54-0x4b9c50 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b9b54(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int local_1c;
  undefined *local_18;
  undefined1 local_14;
  
  iVar4 = param_3;
  local_1c = param_2;
  while( true ) {
    iVar2 = FUN_004b8974(*(undefined4 *)(param_1 + 0x68));
    if (iVar2 == 0) {
      *(undefined4 *)(param_1 + 0x6c) = 0;
      while (*(int *)(param_1 + 0x6c) == 0) {
        cVar1 = FUN_004b897c(param_1,DAT_004b9c54);
        if (cVar1 == '\0') {
          return;
        }
        FUN_004b9a94(param_1);
        *(undefined4 *)(param_1 + 0x74) = *(undefined4 *)(param_1 + 0x70);
        *(undefined4 *)(param_1 + 0x6c) = *(undefined4 *)(param_1 + 0x78);
        uVar3 = FUN_004b899c(param_1);
        *(undefined4 *)(param_1 + 0x80) = uVar3;
      }
    }
    FUN_004b889c(*(undefined4 *)(param_1 + 0x68),param_1 + 0x74,&local_1c,iVar4,
                 *(int *)(param_1 + 0x6c) - (*(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x70)));
    if (*(int *)(*(int *)(param_1 + 0x68) + 0x3c) == 1) break;
    if (*(int *)(*(int *)(param_1 + 0x68) + 0x3c) != 0) {
      local_18 = &DAT_004b9c60;
      local_14 = 0xb;
      FUN_004b8810(s_Cannot_load_image__Compression_e_004b9cb0,&local_18,0);
    }
    iVar4 = param_3 - (local_1c - param_2);
    if (iVar4 == 0) {
      return;
    }
  }
  iVar4 = FUN_004b8978(*(undefined4 *)(param_1 + 0x68));
  if ((iVar4 == 0) && (iVar4 = FUN_004b8974(*(undefined4 *)(param_1 + 0x68)), iVar4 == 0)) {
    return;
  }
  local_18 = &DAT_004b9c60;
  local_14 = 0xb;
  FUN_004b8810(s_Cannot_load_image__Extra_compres_004b9c6c,&local_18,0);
  return;
}

