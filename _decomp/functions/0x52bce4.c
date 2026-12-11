// rea decompile_all
// name: FUN_0052bce4
// address: 0x52bce4
// body: available
// range: 0x52bce4-0x52be44 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052bce4(int param_1,undefined4 param_2,char param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0xd4) != 0) {
    iVar2 = FUN_0052ceb0(param_1);
    if (((iVar2 == 1) && (*(int *)(*(int *)(param_1 + 0xd4) + 0x54) == 2)) ||
       (iVar2 = FUN_0052ceb0(param_1), iVar2 == 2)) {
      if (*(int *)(*(int *)(param_1 + 0xd4) + 100) != 0) {
        FUN_004043ac();
      }
      iVar2 = *(int *)(param_1 + 0xd4);
      *(undefined4 *)(iVar2 + 100) = *(undefined4 *)(iVar2 + 0x60);
      *(undefined4 *)(iVar2 + 0x60) = 0;
      if (*(int *)(iVar2 + 0x68) != 0) {
        FUN_00414340(iVar2 + 0x68);
      }
    }
    if (param_3 != '\0') {
      uVar1 = FUN_0052ceb0(param_1);
      *(undefined4 *)(*(int *)(param_1 + 0xd4) + 0x54) = uVar1;
    }
    iVar2 = *(int *)(param_1 + 0xd4);
    *(undefined4 *)(iVar2 + 0x5c) = param_2;
    *(char *)(iVar2 + 0x58) = param_3;
    FUN_00451b1c(iVar2,1);
    *(undefined4 *)(param_1 + 0xd8) = param_4;
    uVar1 = FUN_0052ceb0(param_1);
    FUN_0052da64(*(undefined4 *)(param_1 + 0xd4),uVar1,1);
    iVar2 = FUN_0052ceb0(param_1);
    if (iVar2 == 2) {
      *(undefined4 *)(*(int *)(param_1 + 0xd4) + 0x50) = param_2;
    }
    return;
  }
  iVar2 = *(int *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x34);
  if (iVar2 == 0) {
    return;
  }
  uVar1 = FUN_0052d6c0(PTR_PTR_0052b2f8,1,iVar2);
  *(undefined4 *)(param_1 + 0xd4) = uVar1;
  *(undefined4 *)(param_1 + 0xd8) = param_4;
  uVar1 = FUN_00460b1c(*(undefined4 *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x34));
  *(undefined4 *)(*(int *)(param_1 + 0xd4) + 0x48) = uVar1;
  if (*(int *)(param_1 + 0xd4) == 0) {
    return;
  }
  FUN_00451b1c(*(int *)(param_1 + 0xd4),0);
  iVar2 = *(int *)(param_1 + 0xd4);
  *(int *)(iVar2 + 0x4c) = param_1;
  *(undefined4 *)(iVar2 + 0x5c) = param_2;
  FUN_00451b2c(iVar2,0xc);
  uVar1 = FUN_0052ceb0(param_1);
  FUN_0052da64(*(undefined4 *)(param_1 + 0xd4),uVar1,1);
  return;
}

