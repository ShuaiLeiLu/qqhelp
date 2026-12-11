// rea decompile_all
// name: FUN_0065710c
// address: 0x65710c
// body: available
// range: 0x65710c-0x657280 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0065710c(int param_1,char param_2)

{
  undefined4 uVar1;
  HMODULE hModule;
  FARPROC pFVar2;
  int iVar3;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar4 = extraout_DL;
  }
  FUN_004322c8(param_1,0);
  uVar1 = FUN_00402ee0(0x400);
  *(undefined4 *)(param_1 + 0x21c) = uVar1;
  *(undefined4 *)(param_1 + 0x34) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x1d0) = 5000;
  *(undefined4 *)(param_1 + 0x1d4) = 0x20;
  *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
  *(undefined1 *)(param_1 + 0x1d8) = 0;
  *(undefined4 *)(param_1 + 0x208) = 0;
  *(undefined4 *)(param_1 + 0x20c) = 0;
  *(undefined4 *)(param_1 + 0x210) = 0;
  uVar1 = FUN_004718a8();
  *(undefined4 *)(param_1 + 0x38) = uVar1;
  hModule = LoadLibraryA(s_ICMP_DLL_00657284);
  *(HMODULE *)(param_1 + 0x30) = hModule;
  if (hModule == (HMODULE)0xffffffff) {
    FUN_004124e0(PTR_DAT_00656c4c,1,s_Unable_to_load_ICMP_DLL_006572c8);
    FUN_00404c50();
  }
  else {
    pFVar2 = GetProcAddress(hModule,s_IcmpCreateFile_00657290);
    *(FARPROC *)(param_1 + 0x208) = pFVar2;
    pFVar2 = GetProcAddress(*(HMODULE *)(param_1 + 0x30),s_IcmpCloseHandle_006572a0);
    *(FARPROC *)(param_1 + 0x20c) = pFVar2;
    pFVar2 = GetProcAddress(*(HMODULE *)(param_1 + 0x30),s_IcmpSendEcho_006572b0);
    *(FARPROC *)(param_1 + 0x210) = pFVar2;
  }
  if (((*(int *)(param_1 + 0x208) == 0) || (*(int *)(param_1 + 0x20c) == 0)) ||
     (*(int *)(param_1 + 0x210) == 0)) {
    FUN_004124e0(PTR_DAT_00656c4c,1,s_Failure_to_import_one_or_more_ro_006572e8);
    FUN_00404c50();
  }
  iVar3 = WSAStartup(0x101,(LPWSADATA)(param_1 + 0x3c));
  if (iVar3 != 0) {
    FUN_004124e0(PTR_DAT_00656c4c,1,s_Error_starting_Winsock_00657328);
    FUN_00404c50();
  }
  uVar1 = FUN_00402ee0(8);
  *(undefined4 *)(param_1 + 0x214) = uVar1;
  uVar1 = (**(code **)(param_1 + 0x208))();
  *(undefined4 *)(param_1 + 0x34) = uVar1;
  if (cVar4 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_20;
  }
  return param_1;
}

