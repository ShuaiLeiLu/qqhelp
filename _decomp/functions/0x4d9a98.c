// rea decompile_all
// name: FUN_004d9a98
// address: 0x4d9a98
// body: available
// range: 0x4d9a98-0x4d9c6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004d9a98(int param_1,HWND param_2,undefined4 param_3,int *param_4)

{
  int iVar1;
  uint dwNewLong;
  int iVar2;
  int *piVar3;
  byte bVar4;
  int aiStackY_17f8 [1517];
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  
  bVar4 = 0;
  local_2c = *param_4;
  local_28 = param_4[1];
  local_24 = param_4[2];
  local_20 = param_4[3];
  dwNewLong = GetWindowLongA(param_2,-0x10);
  if (((dwNewLong & 0x200000) == 0x200000) || ((dwNewLong & 0x100000) == 0x100000)) {
    *(undefined1 *)(param_1 + 0x98) = 1;
    SetWindowLongA(param_2,-0x10,dwNewLong & 0xffcfffff);
    local_c = FUN_004e5c34(param_1,param_2,0x83,&param_4,param_3);
    SetWindowLongA(param_2,-0x10,dwNewLong);
    *(undefined1 *)(param_1 + 0x98) = 0;
  }
  else {
    local_c = FUN_004e5c34(param_1,param_2,0x83,&param_4,param_3);
  }
  piVar3 = param_4 + (uint)bVar4 * -2 + 1;
  local_1c = *param_4;
  aiStackY_17f8[(uint)bVar4 * -2 + 0x5f8] = *piVar3;
  aiStackY_17f8[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9] = piVar3[(uint)bVar4 * -2 + 1];
  (aiStackY_17f8 + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9)[(uint)bVar4 * -2 + 1] =
       (piVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
  *(int *)(param_1 + 0x88) = local_1c - local_2c;
  *(int *)(param_1 + 0x8c) = local_24 - local_14;
  *(int *)(param_1 + 0x90) = local_18 - local_28;
  *(int *)(param_1 + 0x94) = local_20 - local_10;
  iVar1 = *(int *)(param_1 + 0x7c);
  if (iVar1 == 0) {
    return local_c;
  }
  if ((dwNewLong & 0x100000) == 0x100000) {
    *(undefined2 *)(iVar1 + 4) = 8;
  }
  else {
    *(undefined2 *)(iVar1 + 4) = 0;
  }
  if (((*(ushort *)(iVar1 + 4) & 8) == 8) &&
     (iVar2 = FUN_004d7ad8(iVar1,1,0), iVar2 <= local_10 - local_18)) {
    iVar2 = FUN_004d7ad8(iVar1,1,0);
    param_4[3] = param_4[3] - iVar2;
    *(undefined1 *)(iVar1 + 0x24) = 1;
  }
  else {
    *(undefined1 *)(iVar1 + 0x24) = 0;
  }
  iVar1 = *(int *)(param_1 + 0x80);
  if ((dwNewLong & 0x200000) == 0x200000) {
    *(undefined2 *)(iVar1 + 4) = 8;
  }
  else {
    *(undefined2 *)(iVar1 + 4) = 0;
  }
  if (((*(byte *)(iVar1 + 4) & 8) == 0) ||
     (iVar2 = FUN_004d7ad8(iVar1,1,0), local_14 - local_1c < iVar2)) {
    *(undefined1 *)(iVar1 + 0x24) = 0;
    return local_c;
  }
  if (*(char *)(param_1 + 0x85) == '\0') {
    iVar2 = FUN_004d7ad8(iVar1,1,0);
    param_4[2] = param_4[2] - iVar2;
  }
  else {
    iVar2 = FUN_004d7ad8(iVar1,1,0);
    *param_4 = *param_4 + iVar2;
  }
  *(undefined1 *)(iVar1 + 0x24) = 1;
  return local_c;
}

