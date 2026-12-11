// rea decompile_all
// name: FUN_004ac9f0
// address: 0x4ac9f0
// body: available
// range: 0x4ac9f0-0x4acaf0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4aca25 (push 0x4acaf1 followed by fs-segment stack chaining); handler 0x4acaf1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ac9f0(void)

{
  LPCSTR lpFileName;
  HANDLE hFindFile;
  BOOL BVar1;
  undefined4 *in_FS_OFFSET;
  char *lpFindFileData;
  undefined *puVar2;
  undefined4 uVar3;
  _WIN32_FIND_DATAA *p_Var4;
  undefined4 uStack_168;
  undefined1 *puStack_164;
  undefined1 *puStack_160;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  _WIN32_FIND_DATAA local_144;
  
  puStack_160 = (undefined1 *)(&local_144 + 1);
  local_158 = 0;
  local_148 = 0;
  local_14c = 0;
  local_150 = 0;
  local_154 = 0;
  puStack_164 = &LAB_004acaf1;
  uStack_168 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_168;
  p_Var4 = &local_144;
  FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_154);
  FUN_0040dac8(local_154,&local_150);
  FUN_00413224(local_150,&local_14c);
  puVar2 = &DAT_004acb08;
  lpFindFileData = s__uTMP_004acb14;
  uVar3 = local_14c;
  FUN_0040565c(&local_148,3);
  lpFileName = (LPCSTR)FUN_0040579c(local_148);
  hFindFile = FindFirstFileA(lpFileName,(LPWIN32_FIND_DATAA)lpFindFileData);
  if (hFindFile != (HANDLE)0xffffffff) {
    do {
      FUN_0040554c(&local_158,local_144.cFileName,0x104,puVar2,uVar3);
      FUN_0040da04(local_158);
      BVar1 = FindNextFileA(hFindFile,&local_144);
    } while (BVar1 != 0);
    FindClose(hFindFile);
  }
  *in_FS_OFFSET = puVar2;
  FUN_00405300(&local_158,5,p_Var4,&LAB_004acaf8);
  return;
}

