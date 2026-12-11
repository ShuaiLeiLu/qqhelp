// rea decompile_all
// name: FUN_005176dc
// address: 0x5176dc
// body: available
// range: 0x5176dc-0x5176dc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005176dc(void)

{
  int *piVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  int in_stack_00000008;
  undefined1 *in_stack_0000000c;
  int in_stack_00000010;
  int in_stack_00000014;
  int in_stack_00000018;
  int iStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  
  puStack_18 = in_stack_0000000c;
  if (-1 < in_stack_00000018 + -1) {
    iStack_1c = in_stack_00000018;
    iVar5 = 0;
    do {
      iStack_8 = 0;
      iStack_c = 0;
      iStack_10 = 0;
      iStack_14 = 0;
      iVar4 = *(int *)(in_stack_00000014 + iVar5 * 8) + -1;
      if (-1 < iVar4) {
        do {
          piVar1 = (int *)(*(int *)(in_stack_00000014 + 4 + iVar5 * 8) + iVar4 * 8);
          iVar2 = piVar1[1];
          if (iVar2 != 0) {
            pbVar3 = (byte *)(in_stack_00000010 + *piVar1);
            iStack_8 = iStack_8 + (uint)pbVar3[2] * iVar2;
            iStack_c = iStack_c + (uint)pbVar3[1] * iVar2;
            iStack_10 = iStack_10 + (uint)*pbVar3 * iVar2;
            iStack_14 = iStack_14 + (uint)pbVar3[3] * iVar2;
          }
          iVar4 = iVar4 + -1;
        } while (iVar4 != -1);
      }
      if (iStack_8 < 0) {
        puStack_18[2] = 0;
      }
      else if (iStack_8 < 0xff0001) {
        puStack_18[2] = (char)((uint)iStack_8 >> 0x10);
      }
      else {
        puStack_18[2] = 0xff;
      }
      if (iStack_c < 0) {
        puStack_18[1] = 0;
      }
      else if (iStack_c < 0xff0001) {
        puStack_18[1] = (char)((uint)iStack_c >> 0x10);
      }
      else {
        puStack_18[1] = 0xff;
      }
      if (iStack_10 < 0) {
        *puStack_18 = 0;
      }
      else if (iStack_10 < 0xff0001) {
        *puStack_18 = (char)((uint)iStack_10 >> 0x10);
      }
      else {
        *puStack_18 = 0xff;
      }
      if (iStack_14 < 0) {
        puStack_18[3] = 0;
      }
      else if (iStack_14 < 0xff0001) {
        puStack_18[3] = (char)((uint)iStack_14 >> 0x10);
      }
      else {
        puStack_18[3] = 0xff;
      }
      if ((int)(puStack_18 + in_stack_00000008) < 0x7fffffff) {
        puStack_18 = puStack_18 + in_stack_00000008;
      }
      iVar5 = iVar5 + 1;
      iStack_1c = iStack_1c + -1;
    } while (iStack_1c != 0);
  }
  return;
}

