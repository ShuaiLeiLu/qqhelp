// rea decompile_all
// name: FUN_005aea08
// address: 0x5aea08
// body: available
// range: 0x5aea08-0x5aeb35 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005aea08(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *local_10;
  
  local_10 = *(int **)(param_1 + 0x100);
  if (param_2 != local_10) {
    if (param_2 == (int *)0x0) {
      if (local_10 != (int *)0x0) {
        if (*(char *)(param_1 + 0x104) == '\0') {
          *(undefined4 *)(param_1 + 0x100) = 0;
          FUN_004325c8(local_10,param_1);
        }
        else {
          *(undefined4 *)(param_1 + 0x100) = 0;
          *(undefined1 *)(param_1 + 0x104) = 0;
          FUN_0059ab38(&local_10);
        }
      }
    }
    else if (param_2[1] == 0) {
      if ((local_10 != (int *)0x0) && (*(char *)(param_1 + 0x104) == '\0')) {
        *(undefined4 *)(param_1 + 0x100) = 0;
        FUN_004325c8(local_10,param_1);
      }
      iVar1 = FUN_004042f0(param_2);
      if (local_10 != (int *)0x0) {
        iVar2 = FUN_004042f0(local_10);
        if (iVar1 != iVar2) {
          *(undefined4 *)(param_1 + 0x100) = 0;
          *(undefined1 *)(param_1 + 0x104) = 0;
          FUN_0059ab38(&local_10);
        }
      }
      if (local_10 == (int *)0x0) {
        local_10 = (int *)FUN_005a3ee8(iVar1,1,param_1);
        *(int **)(param_1 + 0x100) = local_10;
        *(undefined1 *)(param_1 + 0x104) = 1;
      }
      (**(code **)(*local_10 + 8))(local_10,param_2);
    }
    else {
      if (local_10 != (int *)0x0) {
        if (*(char *)(param_1 + 0x104) == '\0') {
          FUN_004325c8(local_10,param_1);
        }
        else {
          *(undefined4 *)(param_1 + 0x100) = 0;
          *(undefined1 *)(param_1 + 0x104) = 0;
          FUN_0059ab38(&local_10);
        }
      }
      *(int **)(param_1 + 0x100) = param_2;
      FUN_00432398(param_2,param_1);
    }
  }
  return;
}

