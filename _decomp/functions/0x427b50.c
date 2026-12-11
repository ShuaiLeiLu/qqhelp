// rea decompile_all
// name: FUN_00427b50
// address: 0x427b50
// body: available
// range: 0x427b50-0x427c16 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00427b50(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int local_1c;
  int local_18;
  
  iVar2 = FUN_00427a38(param_1,param_3);
  if (iVar2 == 0) {
    FUN_00427ac0();
  }
  FUN_0042755c(iVar2,param_2);
  local_1c = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < local_1c + -1) {
    local_18 = 0;
    do {
      iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 4),local_18);
      if ((iVar3 != iVar2) && (iVar6 = *(int *)(*(int *)(iVar3 + 4) + 8) + -1, -1 < iVar6)) {
        do {
          uVar4 = FUN_00428d5c(*(undefined4 *)(iVar3 + 4),iVar6);
          cVar1 = thunk_FUN_004045e8(uVar4,param_2);
          if (cVar1 != '\0') {
            iVar5 = FUN_00427a38(param_1,uVar4);
            if (iVar5 == iVar2) {
              FUN_00428be0(*(undefined4 *)(iVar3 + 4),iVar6);
              FUN_00428b94(*(undefined4 *)(iVar2 + 4),uVar4);
            }
          }
          iVar6 = iVar6 + -1;
        } while (iVar6 != -1);
      }
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  return;
}

