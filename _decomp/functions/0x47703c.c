// rea decompile_all
// name: FUN_0047703c
// address: 0x47703c
// body: available
// range: 0x47703c-0x4770dc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047703c(int *param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  int iStack_c;
  
  if ((*(byte *)(param_1 + 0xbd) & 8) == 0) {
    iStack_c = param_3;
    cVar1 = (**(code **)(*param_1 + 0xe4))();
    if (cVar1 != '\0') {
      if (*(char *)((int)param_1 + 0x22f) == '\x01') {
        if ((*(byte *)(param_1 + 0x8a) & 2) == 0) {
          iStack_c = (uint)iStack_c._1_3_ << 8;
        }
        else {
          iStack_c = CONCAT31(iStack_c._1_3_,3);
        }
      }
      else {
        iStack_c = CONCAT31(iStack_c._1_3_,1);
      }
      FUN_004045b4(param_1,&iStack_c);
      if ((char)iStack_c != '\0') {
        if (param_1 == *(int **)(DAT_0078af2c + 0x44)) {
          FUN_0047a9e0(DAT_0078af2c);
        }
        else if ((char)iStack_c == '\x01') {
          FUN_004771dc(param_1);
        }
        else if ((char)iStack_c == '\x03') {
          FUN_00474dc0(param_1,1);
        }
        else {
          FUN_00477278(param_1);
        }
      }
    }
  }
  else {
    param_1[0x93] = 2;
  }
  return;
}

