// rea decompile_all
// name: FUN_005bfc10
// address: 0x5bfc10
// body: available
// range: 0x5bfc10-0x5bfd4f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1
FUN_005bfc10(int param_1,undefined4 param_2,int *param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6,int *param_7)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 local_9;
  
  local_9 = 0;
  iVar1 = FUN_005986c4(&DAT_005bfd58,param_1,param_2);
  if ((iVar1 != 0) && (iVar1 <= *param_7)) {
    iVar7 = iVar1 + 2;
    iVar2 = FUN_005bed58(&DAT_005bfd64,param_1,0xffffffff,iVar7);
    if ((iVar2 != 0) && (iVar2 <= *param_7)) {
      if (*(char *)(param_1 + -1 + iVar2) == '*') {
        iVar3 = FUN_005986c4(&DAT_005bfd70,param_1,iVar2);
        if (iVar3 == 0) {
          return 0;
        }
        if (*param_7 < iVar3) {
          return 0;
        }
      }
      else {
        iVar3 = iVar2;
      }
      iVar3 = iVar3 + 1;
      iVar4 = FUN_005986c4(&DAT_005bfd70,param_1,iVar3);
      if ((iVar4 != 0) && (iVar4 <= *param_7)) {
        iVar5 = iVar4 + 1;
        iVar6 = FUN_005986c4(&DAT_005bfd7c,param_1,iVar5);
        if ((iVar6 != 0) && (iVar6 <= *param_7)) {
          *param_3 = iVar1;
          *param_7 = iVar6 + 1;
          FUN_004057fc(param_1,iVar7,iVar2 - iVar7,param_6);
          FUN_004057fc(param_1,iVar3,iVar4 - iVar3,param_5);
          FUN_004057fc(param_1,iVar5,iVar6 - iVar5,param_4);
          local_9 = 1;
        }
      }
    }
  }
  return local_9;
}

