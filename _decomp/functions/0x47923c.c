// rea decompile_all
// name: FUN_0047923c
// address: 0x47923c
// body: available
// range: 0x47923c-0x47942c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0047923c(int param_1,char param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  HICON pHVar4;
  LPSTR lpsz;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_124;
  CHAR local_10c [256];
  undefined1 *local_c;
  char local_5;
  
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    local_5 = extraout_DL;
  }
  FUN_004322c8(param_1,0);
  puVar2 = PTR_DAT_00786e1c;
  if (*(short *)(PTR_DAT_00786e1c + 2) == 0) {
    *(int *)(PTR_DAT_00786e1c + 4) = param_1;
    *(undefined1 **)puVar2 = &LAB_0047a9f4;
  }
  puVar2 = PTR_DAT_0078716c;
  if (*(short *)(PTR_DAT_0078716c + 2) == 0) {
    *(int *)(PTR_DAT_0078716c + 4) = param_1;
    *(code **)puVar2 = FUN_0047abec;
  }
  *(undefined1 *)(param_1 + 0x34) = 0;
  uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x90) = uVar3;
  uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0xa8) = uVar3;
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined4 *)(param_1 + 0x84) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 0xff000018;
  *(undefined4 *)(param_1 + 0x78) = 500;
  *(undefined1 *)(param_1 + 0x7c) = 1;
  *(undefined4 *)(param_1 + 0x80) = 0;
  *(undefined4 *)(param_1 + 0x74) = 0x9c4;
  *(undefined1 *)(param_1 + 0x88) = 0;
  *(undefined1 *)(param_1 + 0x9d) = 1;
  *(undefined1 *)(param_1 + 0xb4) = 1;
  uVar3 = FUN_0043cf00(PTR_PTR_00434ed4,1);
  *(undefined4 *)(param_1 + 0x98) = uVar3;
  pHVar4 = LoadIconA(*(HINSTANCE *)PTR_DAT_00786a5c,s_MAINICON_00479430);
  FUN_0043d30c(uVar3,pHVar4);
  iVar1 = *(int *)(param_1 + 0x98);
  *(int *)(iVar1 + 0x14) = param_1;
  *(undefined1 **)(iVar1 + 0x10) = &LAB_0047b24c;
  GetModuleFileNameA(*(HMODULE *)PTR_DAT_00786a5c,local_10c,0x100);
  OemToCharA(local_10c,local_10c);
  local_c = (undefined1 *)FUN_00413438(local_10c,0x5c);
  if (local_c != (undefined1 *)0x0) {
    FUN_0040ddf8(local_10c,(int)local_c + 1);
  }
  local_c = (undefined1 *)FUN_00413480(local_10c,0x2e);
  if (local_c != (undefined1 *)0x0) {
    *local_c = 0;
  }
  lpsz = CharNextA(local_10c);
  CharLowerA(lpsz);
  FUN_0040554c(param_1 + 0x8c,local_10c,0x100);
  if (*PTR_DAT_007864a0 == '\0') {
    FUN_00479558(param_1);
  }
  *(undefined1 *)(param_1 + 0x59) = 1;
  *(undefined1 *)(param_1 + 0x5a) = 1;
  *(undefined1 *)(param_1 + 0x5b) = 1;
  *(undefined1 *)(param_1 + 0x9e) = 1;
  *(undefined4 *)(param_1 + 0xa0) = 0;
  FUN_0047b428(param_1);
  FUN_0047be10(param_1);
  if (local_5 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_124;
  }
  return param_1;
}

