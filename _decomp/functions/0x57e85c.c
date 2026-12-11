// rea decompile_all
// name: FUN_0057e85c
// address: 0x57e85c
// body: available
// range: 0x57e85c-0x57e99a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057e85c(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  if ((((param_1 == 0) || (param_2 == 0)) || (*(int *)(param_2 + 0x1c) == 0)) ||
     ((*(int *)(param_2 + 0x20) == 0 || (*(int *)(param_2 + 0x24) == 0)))) {
    uVar3 = 0xfffffffe;
  }
  else {
    iVar5 = *(int *)(param_2 + 0x1c);
    iVar4 = (**(code **)(param_2 + 0x20))(*(undefined4 *)(param_2 + 0x28),1,0x1bcc);
    if (iVar4 == 0) {
      uVar3 = 0xfffffffc;
    }
    else {
      iVar7 = 0;
      if ((*(int *)(iVar5 + 0x34) != 0) &&
         (iVar7 = (**(code **)(param_2 + 0x20))
                            (*(undefined4 *)(param_2 + 0x28),
                             1 << ((byte)*(undefined4 *)(iVar5 + 0x24) & 0x1f),1), iVar7 == 0)) {
        (**(code **)(param_2 + 0x24))(*(undefined4 *)(param_2 + 0x28),iVar4);
        return 0xfffffffc;
      }
      FUN_0057ab38();
      FUN_0057ab38();
      uVar1 = iVar5 + 0x530;
      uVar2 = *(uint *)(iVar5 + 0x4c);
      if ((uVar1 <= uVar2) && (uVar2 <= iVar5 + 0x1bbcU)) {
        iVar6 = uVar2 - uVar1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + 3;
        }
        *(int *)(iVar4 + 0x4c) = (iVar6 >> 2) * 4 + iVar4 + 0x530;
        iVar6 = *(int *)(iVar5 + 0x50) - uVar1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + 3;
        }
        *(int *)(iVar4 + 0x50) = (iVar6 >> 2) * 4 + iVar4 + 0x530;
      }
      iVar5 = *(int *)(iVar5 + 0x6c) - uVar1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + 3;
      }
      *(int *)(iVar4 + 0x6c) = (iVar5 >> 2) * 4 + iVar4 + 0x530;
      if (iVar7 != 0) {
        FUN_0057ab38();
      }
      *(int *)(iVar4 + 0x34) = iVar7;
      *(int *)(param_1 + 0x1c) = iVar4;
      uVar3 = 0;
    }
  }
  return uVar3;
}

