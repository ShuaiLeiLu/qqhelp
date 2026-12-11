// rea decompile_all
// name: FUN_00472424
// address: 0x472424
// body: available
// range: 0x472424-0x47252b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00472424(char param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar2;
  undefined4 extraout_EDX_03;
  int *piVar3;
  
  piVar3 = (int *)(param_4 + -4);
  FUN_00460b1c(*(undefined4 *)(*piVar3 + 4),param_2,param_3,
               *(undefined4 *)(&DAT_00776fb4 + (uint)*(byte *)(*piVar3 + 0x18) * 0x14),
               *(undefined4 *)(&DAT_00776fdc + (uint)*(byte *)(*piVar3 + 0x34) * 4),
               -(uint)(param_1 != '\0'));
  FUN_00441098();
  uVar1 = extraout_ECX;
  uVar2 = extraout_EDX;
  if (0 < *(int *)(*piVar3 + 0x24)) {
    FUN_00460b1c(*(undefined4 *)(*piVar3 + 4),extraout_EDX,extraout_ECX,
                 *(undefined4 *)(&DAT_00776fb8 + (uint)*(byte *)(*piVar3 + 0x18) * 0x14),
                 *(undefined4 *)(*piVar3 + 0x24),0);
    FUN_00441098();
    uVar1 = extraout_ECX_00;
    uVar2 = extraout_EDX_00;
  }
  if (0 < *(int *)(*piVar3 + 0x38)) {
    FUN_00460b1c(*(undefined4 *)(*piVar3 + 4),uVar2,uVar1,
                 *(undefined4 *)(&DAT_00776fbc + (uint)*(byte *)(*piVar3 + 0x18) * 0x14),
                 *(undefined4 *)(*piVar3 + 0x38),0);
    FUN_00441098();
    uVar1 = extraout_ECX_01;
    uVar2 = extraout_EDX_01;
  }
  if (0 < *(int *)(*piVar3 + 0x30)) {
    FUN_00460b1c(*(undefined4 *)(*piVar3 + 4),uVar2,uVar1,
                 *(undefined4 *)(&DAT_00776fc0 + (uint)*(byte *)(*piVar3 + 0x18) * 0x14),
                 *(undefined4 *)(*piVar3 + 0x30),0);
    FUN_00441098();
    uVar1 = extraout_ECX_02;
    uVar2 = extraout_EDX_02;
  }
  uVar1 = FUN_004358a0(*(undefined4 *)(*piVar3 + 0x28),uVar2,uVar1,0);
  FUN_00460b1c(*(undefined4 *)(*piVar3 + 4),extraout_EDX_03,extraout_ECX_03,
               *(undefined4 *)(&DAT_00776fc4 + (uint)*(byte *)(*piVar3 + 0x18) * 0x14),uVar1);
  FUN_00441098();
  return;
}

