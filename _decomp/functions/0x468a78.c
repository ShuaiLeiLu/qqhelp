// rea decompile_all
// name: FUN_00468a78
// address: 0x468a78
// body: available
// range: 0x468a78-0x468b71 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x468ae5 (push 0x468b72 followed by fs-segment stack chaining); handler 0x468b72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00468a78(undefined4 param_1,undefined4 param_2)

{
  HMODULE hModule;
  IStream *pIVar1;
  int iVar2;
  IStream *pstm;
  HIMAGELIST himl;
  BOOL BVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  if (((DAT_0078af14 == 0) &&
      (DAT_0078af14 = FUN_00412d80(s_comctl32_dll_00468b88), 0x5ffff < DAT_0078af14)) &&
     (hModule = GetModuleHandleA(s_comctl32_dll_00468b98), hModule != (HMODULE)0x0)) {
    uStack_20 = 0x468ac2;
    DAT_0078af18 = GetProcAddress(hModule,s_ImageList_WriteEx_00468ba8);
  }
  pIVar1 = (IStream *)FUN_00432dd0(PTR_PTR_00426cc4,1,param_2);
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_0078af18 == (FARPROC)0x0) {
    pstm = pIVar1;
    if (pIVar1 != (IStream *)0x0) {
      pstm = pIVar1 + 5;
    }
    himl = (HIMAGELIST)FUN_00467588(param_1);
    BVar3 = ImageList_Write(himl,pstm);
    if (BVar3 == 0) {
      FUN_0041259c(PTR_DAT_00425da8,1,PTR_PTR_00786b8c);
      FUN_00404c50();
    }
  }
  else {
    FUN_00467588(param_1);
    iVar2 = (*DAT_0078af18)();
    puVar5 = puVar4;
    if (iVar2 != 0) {
      FUN_0041259c(PTR_DAT_00425da8,1,PTR_PTR_00786b8c);
      FUN_00404c50();
      puVar5 = puVar4;
    }
  }
  *in_FS_OFFSET = uStack_20;
  FUN_004043ac(pIVar1,uStack_20,puVar5);
  return;
}

