// rea decompile_all
// name: FUN_00459804
// address: 0x459804
// body: available
// range: 0x459804-0x45991b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00459804(int param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined1 auStack_18 [8];
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  if ((*(char *)(param_1 + 0x62) == '\0') && ((*(byte *)(param_1 + 0x1c) & 1) == 0)) {
    bVar1 = *(byte *)(param_1 + 0x61);
    if (DAT_0045991c == bVar1) {
      *(undefined4 *)(param_1 + 0x90) = 0;
      *(undefined4 *)(param_1 + 0x94) = 0;
    }
    else {
      if ((bVar1 & 4) == 0) {
        iVar3 = (int)*(uint *)(param_1 + 0x48) >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0x48) & 1) != 0);
        }
        *(int *)(param_1 + 0x88) = iVar3 + *(int *)(param_1 + 0x40);
      }
      else if ((bVar1 & 1) == 0) {
        *(undefined4 *)(param_1 + 0x88) = *(undefined4 *)(param_1 + 0x40);
      }
      else {
        *(undefined4 *)(param_1 + 0x88) = *(undefined4 *)(param_1 + 0x48);
      }
      if ((bVar1 & 8) == 0) {
        iVar3 = (int)*(uint *)(param_1 + 0x4c) >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0x4c) & 1) != 0);
        }
        *(int *)(param_1 + 0x8c) = iVar3 + *(int *)(param_1 + 0x44);
      }
      else if ((bVar1 & 2) == 0) {
        *(undefined4 *)(param_1 + 0x8c) = *(undefined4 *)(param_1 + 0x44);
      }
      else {
        *(undefined4 *)(param_1 + 0x8c) = *(undefined4 *)(param_1 + 0x4c);
      }
      iVar3 = *(int *)(param_1 + 0x30);
      if (iVar3 != 0) {
        if ((*(byte *)(iVar3 + 0x1c) & 2) == 0) {
          cVar2 = FUN_00460e20(iVar3);
          if (cVar2 == '\0') {
            *(undefined4 *)(param_1 + 0x90) = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x48);
            *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x4c);
          }
          else {
            (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),auStack_18);
            *(undefined4 *)(param_1 + 0x90) = uStack_10;
            *(undefined4 *)(param_1 + 0x94) = uStack_c;
          }
        }
        else if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
          *(undefined4 *)(param_1 + 0x90) = *(undefined4 *)(iVar3 + 0x1fa);
          *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(iVar3 + 0x1fe);
        }
      }
    }
  }
  return;
}

