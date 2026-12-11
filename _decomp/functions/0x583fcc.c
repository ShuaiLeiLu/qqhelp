// rea decompile_all
// name: FUN_00583fcc
// address: 0x583fcc
// body: available
// range: 0x583fcc-0x5840b5 inclusive
// range: 0x5840bd-0x5840d3 inclusive
// range: 0x5840db-0x5840f1 inclusive
// range: 0x5840f9-0x584119 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x583feb (push 0x58411a followed by fs-segment stack chaining); handler 0x58411a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58402e (push 0x5840f2 followed by fs-segment stack chaining); handler 0x5840f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58405c (push 0x5840d4 followed by fs-segment stack chaining); handler 0x5840d4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x584084 (push 0x5840b6 followed by fs-segment stack chaining); handler 0x5840b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00583fcc(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  LPCSTR lpFileName;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_128 [128];
  undefined4 uVar2;
  DWORD DVar3;
  DWORD dwShareMode;
  LPSECURITY_ATTRIBUTES lpSecurityAttributes;
  DWORD dwCreationDisposition;
  DWORD dwFlagsAndAttributes;
  HANDLE hTemplateFile;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 local_70 [88];
  LPVOID local_18;
  HANDLE local_14;
  HANDLE local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_74 = (undefined1 *)0x583fe0;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_78 = &LAB_0058411a;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  puStack_74 = local_70 + 0x6c;
  FUN_00583e30(local_70);
  hTemplateFile = (HANDLE)0x0;
  dwFlagsAndAttributes = 0x8000080;
  dwCreationDisposition = 3;
  lpSecurityAttributes = (LPSECURITY_ATTRIBUTES)0x0;
  dwShareMode = 3;
  DVar3 = 0x80000000;
  lpFileName = (LPCSTR)FUN_0040579c(local_8);
  local_10 = CreateFileA(lpFileName,DVar3,dwShareMode,lpSecurityAttributes,dwCreationDisposition,
                         dwFlagsAndAttributes,hTemplateFile);
  if (local_10 == (HANDLE)0xffffffff) {
    FUN_00583ee4(local_70,local_c);
    puVar1 = puStack_74;
    *in_FS_OFFSET = uStack_7c;
    puStack_74 = &LAB_00584121;
    puStack_78 = (undefined1 *)0x584119;
    FUN_004052dc(&local_8,uStack_7c,puVar1);
    return;
  }
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_70 + -0x18;
  local_14 = CreateFileMappingA(local_10,(LPSECURITY_ATTRIBUTES)0x0,2,0,0,(LPCSTR)0x0);
  if (local_14 == (HANDLE)0x0) {
    *in_FS_OFFSET = uVar2;
    CloseHandle(local_10);
    return;
  }
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_128 + 0x94;
  local_18 = MapViewOfFile(local_14,4,0,0,0);
  if (local_18 == (LPVOID)0x0) {
    *in_FS_OFFSET = uVar2;
    CloseHandle(local_14);
    return;
  }
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_128 + 0x88;
  DVar3 = GetFileSize(local_10,(LPDWORD)0x0);
  FUN_00583e64(local_70,local_18,DVar3);
  *in_FS_OFFSET = uVar2;
  UnmapViewOfFile(local_18);
  return;
}

