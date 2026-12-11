// rea decompile_all
// name: FUN_004f4acc
// address: 0x4f4acc
// body: available
// range: 0x4f4acc-0x4f4cbb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f4acc(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined1 auStack_28 [8];
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [16];
  
  cVar1 = (**(code **)(**(int **)(param_1 + 0xac) + 0x50))();
  if (cVar1 != '\0') {
    FUN_00408b9c(*(undefined4 *)(param_2 + 8),auStack_20);
    FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),auStack_20,auStack_28);
    FUN_004f48c0(param_1,auStack_18);
    cVar1 = FUN_00407b88(auStack_18,auStack_28);
    if ((cVar1 == '\0') && (*(int *)(param_1 + 0x88) != 2)) {
      FUN_00408b9c(*(undefined4 *)(param_2 + 8),auStack_20);
      FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),auStack_20,auStack_28);
      FUN_004f3d24(param_1,auStack_18);
      cVar1 = FUN_00407b88(auStack_18,auStack_28);
      if (cVar1 == '\0') {
        FUN_00408b9c(*(undefined4 *)(param_2 + 8),auStack_20);
        FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),auStack_20,auStack_28);
        FUN_004f3dd8(param_1,auStack_18);
        cVar1 = FUN_00407b88(auStack_18,auStack_28);
        if (cVar1 == '\0') {
          if (*(int *)(param_1 + 0x88) == 2) {
            FUN_00408b9c(*(undefined4 *)(param_2 + 8),auStack_20);
            FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),auStack_20,auStack_28);
            iVar2 = FUN_004f3f4c(param_1,auStack_28);
            if (iVar2 != *(int *)(*(int *)(param_1 + 0xac) + 0x20c)) {
              FUN_0044f730(*(int *)(param_1 + 0xac),iVar2);
            }
          }
          else {
            FUN_004f478c(param_1,4,0);
            FUN_004f478c(param_1,0,0);
            FUN_004f478c(param_1,1,0);
          }
        }
        else if (*(int *)(param_1 + 0x84) != 2) {
          FUN_004f478c(param_1,1,1);
        }
      }
      else if (*(int *)(param_1 + 0x80) != 2) {
        FUN_004f478c(param_1,0,1);
      }
    }
    else if (*(int *)(param_1 + 0x88) == 2) {
      FUN_00407b80((int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),auStack_20);
      FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),auStack_20,auStack_28);
      iVar2 = FUN_004f3f4c(param_1,auStack_28);
      iVar2 = iVar2 - *(int *)(param_1 + 0x134);
      if (iVar2 != *(int *)(*(int *)(param_1 + 0xac) + 0x20c)) {
        FUN_0044f730(*(int *)(param_1 + 0xac),iVar2);
      }
    }
    else {
      FUN_004f478c(param_1,4,1);
    }
    if (param_1 != 0) {
      FUN_004f4abc(param_1);
    }
  }
  return;
}

