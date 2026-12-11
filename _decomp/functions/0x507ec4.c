// rea decompile_all
// name: FUN_00507ec4
// address: 0x507ec4
// body: available
// range: 0x507ec4-0x50802d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00507ec4(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  
  *(undefined4 *)(param_1 + 0x2f0) = 0xf;
  *(undefined4 *)(param_1 + 0x2f4) = 0xf;
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
  if (cVar1 != '\0') {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
    if (iVar2 == 0) {
      return;
    }
    if (*(int *)(param_1 + 0x298) == 0) {
      pcVar7 = s_SICONCLOSE_00508038;
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      uVar3 = *(undefined4 *)(iVar2 + 0x789c);
      uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      pcVar6 = (char *)0x507f5b;
      iVar2 = FUN_00566f04(uVar4,uVar3,s_GLOBALINFO_0050804c,pcVar7);
      *(int *)(param_1 + 0x2ec) = iVar2;
      if (iVar2 < 0) {
        pcVar6 = s_BICONCLOSE_00508060;
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        uVar3 = *(undefined4 *)(iVar2 + 0x789c);
        uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        uVar3 = FUN_00566f04(uVar4,uVar3,s_GLOBALINFO_0050804c,pcVar6);
        *(undefined4 *)(param_1 + 0x2ec) = uVar3;
      }
      if (-1 < *(int *)(param_1 + 0x2ec)) {
        iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        iVar2 = *(int *)(param_1 + 0x2ec);
        uVar3 = FUN_004b5f40(*(int *)(iVar5 + 0x788c) + iVar2 * 0x38,iVar2 * 7,iVar2,pcVar6);
        uVar3 = FUN_0043db50(uVar3,8);
        *(undefined4 *)(param_1 + 0x2f0) = uVar3;
        iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        uVar3 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(param_1 + 0x2ec) * 0x38);
        *(undefined4 *)(param_1 + 0x2f4) = uVar3;
      }
    }
    else {
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
      uVar3 = FUN_00566eac(uVar3,*(undefined4 *)(param_1 + 0x298));
      *(undefined4 *)(param_1 + 0x2ec) = uVar3;
    }
  }
  if ((char)PTR_LAB_00408cff_1_0077ae18 == '\0') {
    PTR_LAB_00408cff_1_0077ae18._0_1_ = 1;
    FUN_005080e8(param_1,*(undefined1 *)(param_1 + 0x28d));
    PTR_LAB_00408cff_1_0077ae18._0_1_ = '\0';
  }
  return;
}

