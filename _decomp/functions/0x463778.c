// rea decompile_all
// name: FUN_00463778
// address: 0x463778
// body: available
// range: 0x463778-0x4639a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00463778(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (*(char *)(*(int *)(param_1 + 0x14) + 0x10) == '\x01') {
    iVar1 = FUN_00462ef4(param_1);
    if (*(int *)(*(int *)(param_4 + -4) + 4) <= iVar1) {
      iVar1 = FUN_00462ef4(param_1);
      if (iVar1 - *(int *)(*(int *)(param_4 + -8) + 0xc) <= *(int *)(*(int *)(param_4 + -4) + 4)) {
        **(undefined4 **)(param_4 + -0xc) = 0x12;
        *(int *)(param_4 + -0x10) = param_1;
        goto LAB_00463955;
      }
    }
  }
  if (*(char *)(*(int *)(param_1 + 0x14) + 0x10) == '\x02') {
    iVar1 = FUN_00462ef4(param_1);
    if (**(int **)(param_4 + -4) <= iVar1) {
      iVar1 = FUN_00462ef4(param_1);
      if (iVar1 - *(int *)(*(int *)(param_4 + -8) + 0xc) <= **(int **)(param_4 + -4)) {
        **(undefined4 **)(param_4 + -0xc) = 0x12;
        *(int *)(param_4 + -0x10) = param_1;
        goto LAB_00463955;
      }
    }
  }
  if (*(int *)(param_1 + 4) != 0) {
    iVar1 = FUN_00462aa0(param_1,1);
    iVar2 = FUN_00462aa0(param_1,2);
    if (*(char *)(*(int *)(param_4 + -8) + 0x1c) == '\0') {
      if (((iVar2 <= **(int **)(param_4 + -4)) &&
          (**(int **)(param_4 + -4) <= iVar2 + *(int *)(*(int *)(param_4 + -8) + 0x18))) &&
         (iVar1 <= *(int *)(*(int *)(param_4 + -4) + 4))) {
        iVar2 = FUN_00462b24(param_1,1);
        if (*(int *)(*(int *)(param_4 + -4) + 4) <= iVar1 + iVar2) {
          *(int *)(param_4 + -0x10) = param_1;
          if (*(int *)(*(int *)(param_4 + -4) + 4) < *(int *)(*(int *)(param_1 + 4) + 0x44) + 0xf) {
            **(undefined4 **)(param_4 + -0xc) = 0x14;
          }
          else {
            **(undefined4 **)(param_4 + -0xc) = 2;
          }
        }
      }
    }
    else if (((iVar1 <= *(int *)(*(int *)(param_4 + -4) + 4)) &&
             (*(int *)(*(int *)(param_4 + -4) + 4) <=
              iVar1 + *(int *)(*(int *)(param_4 + -8) + 0x18))) &&
            (iVar2 <= **(int **)(param_4 + -4))) {
      iVar1 = FUN_00462b24(param_1,2);
      if (**(int **)(param_4 + -4) <= iVar2 + iVar1) {
        *(int *)(param_4 + -0x10) = param_1;
        if (*(int *)(*(int *)(param_1 + 4) + 0x40) + *(int *)(*(int *)(param_1 + 4) + 0x48) + -0xf <
            **(int **)(param_4 + -4)) {
          **(undefined4 **)(param_4 + -0xc) = 0x14;
        }
        else {
          **(undefined4 **)(param_4 + -0xc) = 2;
        }
      }
    }
  }
LAB_00463955:
  if (*(int *)(param_4 + -0x10) == 0) {
    iVar1 = FUN_00462fd0(param_1);
    if (iVar1 != 0) {
      FUN_00462fd0(param_1);
      FUN_00463778();
    }
  }
  if (*(int *)(param_4 + -0x10) == 0) {
    iVar1 = FUN_00462ff8(param_1);
    if (iVar1 != 0) {
      FUN_00462ff8(param_1);
      FUN_00463778();
    }
  }
  return;
}

