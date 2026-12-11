// rea decompile_all
// name: FUN_00464d7c
// address: 0x464d7c
// body: available
// range: 0x464d7c-0x464eb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00464d7c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar2 = *(int *)(param_1 + 0x14);
  if ((iVar2 != 0) && (iVar2 != *(int *)(*(int *)(param_4 + -4) + 100))) {
    iVar2 = FUN_004629b8(iVar2);
    if (iVar2 == 1) {
      FUN_00464d7c(*(undefined4 *)(param_1 + 0x14));
    }
  }
  iVar2 = FUN_004629b8(*(undefined4 *)(param_1 + 0x14));
  if ((iVar2 == 1) || (*(int *)(param_1 + 0x24) == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
    iVar2 = *(int *)(*(int *)(param_4 + -4) + 0x18) + *(int *)(*(int *)(param_4 + -4) + 0xc) + 0xe;
    iVar3 = FUN_00462fdc(param_1);
    if (iVar3 == 0) {
      iVar3 = FUN_00462fd0(param_1);
      if (iVar3 != 0) {
        FUN_00462fd0(param_1);
        iVar3 = FUN_00462ef4();
        if (iVar3 - *(int *)(param_1 + 0x24) < iVar2) {
          bVar1 = true;
        }
        else {
          iVar2 = FUN_00462a10(param_1);
          FUN_00462f1c(param_1,iVar2 + *(int *)(param_1 + 0x24));
          FUN_00462fd0(param_1);
          FUN_00462f70();
        }
      }
    }
    else {
      uVar4 = FUN_00462fdc(param_1);
      iVar3 = FUN_00462ef4(uVar4);
      iVar5 = FUN_00462a10(uVar4);
      if ((iVar3 - iVar5) - *(int *)(param_1 + 0x24) < iVar2) {
        bVar1 = true;
      }
      else {
        iVar2 = FUN_00462ef4(uVar4);
        FUN_00462f1c(uVar4,iVar2 - *(int *)(param_1 + 0x24));
        iVar2 = FUN_00462ef4(uVar4);
        FUN_00462f1c(param_1,iVar2 + *(int *)(param_1 + 0x24));
        FUN_00462fdc(param_1);
        FUN_00462f70();
      }
    }
  }
  if (bVar1) {
    FUN_00462bdc(*(undefined4 *)(param_1 + 0x14));
  }
  FUN_004632ac(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_1 + 0x14));
  return;
}

