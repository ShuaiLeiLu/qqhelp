// rea decompile_all
// name: FUN_00579634
// address: 0x579634
// body: available
// range: 0x579634-0x579743 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00579634(int param_1,char param_2)

{
  undefined4 uVar1;
  HANDLE pvVar2;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  _SYSTEM_INFO local_30;
  LARGE_INTEGER local_c;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    cVar3 = extraout_DL;
  }
  FUN_0040437c(param_1,0);
  uVar1 = FUN_004ae180(PTR_DAT_004adb2c,1);
  *(undefined4 *)(param_1 + 4) = uVar1;
  uVar1 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x18) = uVar1;
  uVar1 = FUN_004ae180(PTR_DAT_004adb2c,1);
  *(undefined4 *)(param_1 + 8) = uVar1;
  uVar1 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x40) = uVar1;
  uVar1 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x44) = uVar1;
  GetSystemInfo(&local_30);
  *(DWORD *)(param_1 + 0x28) = local_30.dwNumberOfProcessors;
  *(undefined4 *)(param_1 + 0x4c) = 0x14;
  *(undefined4 *)(param_1 + 0x48) = 100;
  *(undefined4 *)(param_1 + 0x2c) = 30000;
  *(undefined4 *)(param_1 + 0x50) = 0;
  pvVar2 = CreateSemaphoreA((LPSECURITY_ATTRIBUTES)0x0,0,0x7fffffff,(LPCSTR)0x0);
  *(HANDLE *)(param_1 + 0x54) = pvVar2;
  local_c.s.LowPart = 0xffffffff;
  local_c.s.HighPart = -1;
  pvVar2 = CreateWaitableTimerA((LPSECURITY_ATTRIBUTES)0x0,0,(LPCSTR)0x0);
  *(HANDLE *)(param_1 + 0x58) = pvVar2;
  if (pvVar2 == (HANDLE)0x0) {
    pvVar2 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
    *(HANDLE *)(param_1 + 0x58) = pvVar2;
  }
  else {
    SetWaitableTimer(pvVar2,&local_c,30000,(PTIMERAPCROUTINE)0x0,(LPVOID)0x0,0);
  }
  if (cVar3 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_4c;
  }
  return param_1;
}

