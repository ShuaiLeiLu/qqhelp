// rea decompile_all
// name: FUN_0054cc24
// address: 0x54cc24
// body: available
// range: 0x54cc24-0x54ccef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054cc24(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(char *)(param_1 + 0x40) != '\0') {
    if (*(char *)(param_1 + 0x60) == '\0') {
      if (*(int *)(param_1 + 0x58) < 1) {
        *(undefined4 *)(param_1 + 0x5c) = 0xffffffff;
        FUN_00451b1c(param_1,0);
        if (*(int *)(param_1 + 0x6c) != 0) {
          FUN_00414340(param_1 + 0x6c);
        }
        if (*(int *)(param_1 + 0x68) != 0) {
          FUN_00414340(param_1 + 0x68);
        }
      }
      else {
        iVar1 = FUN_0054cd88(param_1);
        uVar2 = FUN_0043da8c(iVar1 * *(int *)(param_1 + 0x58),0xff);
        uVar2 = FUN_0043db50(0,uVar2);
        FUN_0054cd9c(param_1,uVar2);
        *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + -1;
      }
    }
    else if (*(int *)(param_1 + 0x58) < *(int *)(param_1 + 100)) {
      iVar1 = FUN_0054cd88(param_1);
      uVar2 = FUN_0043da8c(iVar1 * *(int *)(param_1 + 0x58),0xff);
      uVar2 = FUN_0043db50(uVar2,0);
      FUN_0054cd9c(param_1,uVar2);
      *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + 1;
    }
    else {
      FUN_0054c298(param_1);
      if (*(int *)(param_1 + 100) != -1) {
        *(undefined4 *)(param_1 + 100) = 0xffffffff;
        FUN_0054cd9c(param_1,0xff);
      }
    }
  }
  return;
}

