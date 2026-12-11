// rea decompile_all
// name: FUN_0040ed54
// address: 0x40ed54
// body: available
// range: 0x40ed54-0x40ee33 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x40ee2f to 0x40f025 FUN_0040f025 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040ed54(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4,
                 undefined4 param_5,int param_6,byte param_7)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int extraout_ECX;
  undefined4 extraout_EDX;
  undefined *puVar4;
  undefined1 *puVar5;
  byte bVar6;
  ushort local_30 [12];
  int local_18;
  undefined1 local_12;
  undefined1 local_11;
  undefined4 local_10;
  undefined1 local_a;
  undefined1 local_9;
  undefined1 *local_8;
  
  bVar6 = 0;
  local_9 = param_4[3];
  local_a = param_4[2];
  local_10 = *(undefined4 *)(param_4 + 8);
  local_11 = *param_4;
  local_12 = param_4[1];
  local_18 = 0;
  iVar1 = 0x13;
  if ((char)param_3 == '\0') {
    iVar1 = param_6;
    if (param_6 < 2) {
      iVar1 = 2;
    }
    if (0x12 < iVar1) {
      iVar1 = 0x12;
    }
  }
  uVar2 = 9999;
  if (1 < param_7) {
    uVar2 = param_5;
  }
  local_8 = param_1;
  FUN_0040f320(local_30,param_2,param_3,uVar2,iVar1);
  puVar5 = local_8;
  uVar3 = local_30[0] - 0x7fff;
  if (uVar3 < 2) {
    FUN_0040ee57(uVar3,extraout_EDX,uVar3);
    puVar4 = &DAT_0040ee48 + local_18 + extraout_ECX * 3;
    for (iVar1 = 3; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
    }
  }
  else {
    uVar3 = (uint)param_7;
    if ((param_7 != 1) && ((4 < param_7 || (iVar1 < (short)local_30[0])))) {
      uVar3 = 0;
    }
    (*(code *)(*(int *)((int)&PTR_LAB_0040ee34 + local_18 + uVar3 * 4) + local_18))();
  }
  FUN_0040f025((int)puVar5 - (int)local_8);
  return;
}

