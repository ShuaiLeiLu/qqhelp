// rea decompile_all
// name: FUN_0057cba8
// address: 0x57cba8
// body: available
// range: 0x57cba8-0x57cc69 inclusive
// range: 0x57cc6f-0x57cccf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057cba8(int *param_1,int param_2)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  
  do {
    do {
      if (param_1[0x1d] == 0) {
        FUN_0057bf98(param_1);
        if (param_1[0x1d] == 0) {
          if (param_2 == 0) {
            return 0;
          }
          if (param_1[0x17] < 0) {
            iVar3 = 0;
          }
          else {
            iVar3 = param_1[0xe] + param_1[0x17];
          }
          FUN_00580878(param_1,iVar3,param_1[0x1b] - param_1[0x17],param_2 == 4);
          param_1[0x17] = param_1[0x1b];
          FUN_0057b1b8(*param_1);
          if (*(int *)(*param_1 + 0x10) == 0) {
            if (param_2 != 4) {
              return 0;
            }
            uVar2 = 2;
          }
          else if (param_2 == 4) {
            uVar2 = 3;
          }
          else {
            uVar2 = 1;
          }
          return uVar2;
        }
      }
      param_1[0x18] = 0;
      bVar1 = *(byte *)(param_1[0xe] + param_1[0x1b]);
      *(undefined2 *)(param_1[0x5a9] + param_1[0x5a8] * 2) = 0;
      iVar3 = param_1[0x5a8];
      param_1[0x5a8] = param_1[0x5a8] + 1;
      *(byte *)(param_1[0x5a6] + iVar3) = bVar1;
      *(short *)(param_1 + bVar1 + 0x25) = (short)param_1[bVar1 + 0x25] + 1;
      param_1[0x1d] = param_1[0x1d] + -1;
      param_1[0x1b] = param_1[0x1b] + 1;
    } while (param_1[0x5a7] + -1 != param_1[0x5a8]);
    if (param_1[0x17] < 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = param_1[0xe] + param_1[0x17];
    }
    FUN_00580878(param_1,iVar3,param_1[0x1b] - param_1[0x17],0);
    param_1[0x17] = param_1[0x1b];
    FUN_0057b1b8(*param_1);
  } while (*(int *)(*param_1 + 0x10) != 0);
  return 0;
}

