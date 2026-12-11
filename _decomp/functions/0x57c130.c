// rea decompile_all
// name: FUN_0057c130
// address: 0x57c130
// body: available
// range: 0x57c130-0x57c222 inclusive
// range: 0x57c228-0x57c28b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057c130(int *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = 0xffff;
  if (param_1[3] - 5U < 0xffff) {
    uVar4 = param_1[3] - 5U;
  }
  do {
    if ((uint)param_1[0x1d] < 2) {
      FUN_0057bf98(param_1);
      if ((param_1[0x1d] == 0) && (param_2 == 0)) {
        return 0;
      }
      if (param_1[0x1d] == 0) {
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
          if (param_2 == 4) {
            return 2;
          }
          return 0;
        }
        if (param_2 == 4) {
          return 3;
        }
        return 1;
      }
    }
    param_1[0x1b] = param_1[0x1b] + param_1[0x1d];
    param_1[0x1d] = 0;
    uVar1 = param_1[0x1b];
    uVar2 = param_1[0x17] + uVar4;
    if ((uVar1 == 0) || (uVar2 <= uVar1)) {
      param_1[0x1d] = uVar1 - uVar2;
      param_1[0x1b] = uVar2;
      if (param_1[0x17] < 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = param_1[0xe] + param_1[0x17];
      }
      FUN_00580878(param_1,iVar3,param_1[0x1b] - param_1[0x17],0);
      param_1[0x17] = param_1[0x1b];
      FUN_0057b1b8(*param_1);
      if (*(int *)(*param_1 + 0x10) == 0) {
        return 0;
      }
    }
    if (param_1[0xb] - 0x106U <= (uint)(param_1[0x1b] - param_1[0x17])) {
      if (param_1[0x17] < 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = param_1[0xe] + param_1[0x17];
      }
      FUN_00580878(param_1,iVar3,param_1[0x1b] - param_1[0x17],0);
      param_1[0x17] = param_1[0x1b];
      FUN_0057b1b8(*param_1);
      if (*(int *)(*param_1 + 0x10) == 0) {
        return 0;
      }
    }
  } while( true );
}

