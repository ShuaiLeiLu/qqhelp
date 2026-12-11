// rea decompile_all
// name: FUN_00406a60
// address: 0x406a60
// body: available
// range: 0x406a60-0x406b5d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00406a60(int param_1,int param_2,int param_3,undefined4 *param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *local_14;
  int local_10;
  
  local_14 = (undefined4 *)0x0;
  if (param_1 != 0) {
    if (param_3 < 0) {
      param_5 = param_5 + param_3;
      param_3 = 0;
    }
    iVar1 = *(int *)(param_1 + -4);
    if (iVar1 < param_3) {
      param_3 = iVar1;
    }
    if (iVar1 - param_3 < param_5) {
      param_5 = iVar1 - param_3;
    }
    if (param_5 < 0) {
      param_5 = 0;
    }
    if (0 < param_5) {
      iVar1 = param_2 + (uint)*(byte *)(param_2 + 1);
      iVar2 = *(int *)(iVar1 + 2);
      piVar3 = *(int **)(iVar1 + 6);
      if (piVar3 == (int *)0x0) {
        local_10 = 0;
      }
      else {
        local_10 = *piVar3;
      }
      local_14 = (undefined4 *)
                 FUN_00402ee0((int)((longlong)param_5 * (longlong)iVar2) + 8,
                              (int)((ulonglong)((longlong)param_5 * (longlong)iVar2) >> 0x20));
      *local_14 = 1;
      local_14[1] = param_5;
      local_14 = local_14 + 2;
      param_1 = param_1 + param_3 * iVar2;
      if (0 < param_5) {
        if (local_10 == 0) {
          FUN_00403188(param_1,local_14,param_5 * iVar2);
        }
        else {
          FUN_00403aac(local_14,param_5 * iVar2,0);
          FUN_00406868(local_14,param_1,local_10,param_5);
        }
      }
    }
  }
  FUN_00406880(param_4,param_2);
  *param_4 = local_14;
  return;
}

