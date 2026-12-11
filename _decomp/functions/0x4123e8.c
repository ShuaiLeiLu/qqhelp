// rea decompile_all
// name: FUN_004123e8
// address: 0x4123e8
// body: available
// range: 0x4123e8-0x4124a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004123e8(undefined4 param_1,undefined4 param_2)

{
  DWORD DVar1;
  HANDLE pvVar2;
  HINSTANCE hInstance;
  CHAR *pCVar3;
  undefined *lpBuffer;
  UINT uID;
  DWORD *pDVar4;
  LPOVERLAPPED p_Var5;
  int cchBufferMax;
  DWORD local_444;
  CHAR local_440 [64];
  CHAR local_400 [1024];
  
  FUN_00412250(param_1,param_2,local_400,0x400);
  if (*PTR_DAT_007872a0 == '\0') {
    cchBufferMax = 0x40;
    pCVar3 = local_440;
    uID = *(UINT *)(PTR_PTR_0078689c + 4);
    hInstance = (HINSTANCE)FUN_00406c48(DAT_00788668);
    LoadStringA(hInstance,uID,pCVar3,cchBufferMax);
    MessageBoxA((HWND)0x0,local_400,local_440,0x2010);
  }
  else {
    FUN_00403848(PTR_DAT_007869c0);
    FUN_004030e8();
    CharToOemA(local_400,local_400);
    pDVar4 = &local_444;
    p_Var5 = (LPOVERLAPPED)0x0;
    DVar1 = FUN_0040ddbc(local_400);
    pCVar3 = local_400;
    pvVar2 = GetStdHandle(0xfffffff4);
    WriteFile(pvVar2,pCVar3,DVar1,pDVar4,p_Var5);
    pDVar4 = &local_444;
    p_Var5 = (LPOVERLAPPED)0x0;
    DVar1 = 2;
    lpBuffer = &DAT_004124ac;
    pvVar2 = GetStdHandle(0xfffffff4);
    WriteFile(pvVar2,lpBuffer,DVar1,pDVar4,p_Var5);
  }
  return;
}

