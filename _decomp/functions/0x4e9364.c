// rea decompile_all
// name: FUN_004e9364
// address: 0x4e9364
// body: available
// range: 0x4e9364-0x4e94c9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e9364(int param_1,char param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (((((*(uint *)PTR_DAT_00786654 & 4) == 4) || ((*(uint *)PTR_DAT_00786654 & 9) == 9)) &&
      ((*(uint *)PTR_DAT_00786654 & 3) != 3)) &&
     (((*(uint *)PTR_DAT_00786654 & 2) != 2 && ((*(uint *)PTR_DAT_00786654 & 5) != 5)))) {
    if (param_2 == '\0') {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),0xff,param_3,s_RADIOUNCHECKED_004e9540);
      uVar1 = *(undefined4 *)(iVar2 + 0x789c);
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
    }
    else if ((char)(param_2 + -1) == '\0') {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),0,param_3,s_RADIOCHECKED_004e9528);
      uVar1 = *(undefined4 *)(iVar2 + 0x789c);
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
    }
    else {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),param_2 + -1,param_3,s_BOXGRAYED_004e9514
                          );
      uVar1 = *(undefined4 *)(iVar2 + 0x789c);
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
    }
  }
  else if (param_2 == '\0') {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),0xff,param_3,s_BOXUNCHECKED_004e94fc);
    uVar1 = *(undefined4 *)(iVar2 + 0x789c);
    uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
  }
  else {
    if ((char)(param_2 + -1) != '\0') {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),param_2 + -1,param_3,s_BOXGRAYED_004e9514
                          );
      uVar1 = *(undefined4 *)(iVar2 + 0x789c);
      uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
      return;
    }
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),0,param_3,s_BOXCHECKED_004e94d4);
    uVar1 = *(undefined4 *)(iVar2 + 0x789c);
    uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    FUN_00566f04(uVar3,uVar1,s_GLOBALINFO_004e94e8);
  }
  return;
}

