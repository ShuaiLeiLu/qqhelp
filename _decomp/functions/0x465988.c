// rea decompile_all
// name: FUN_00465988
// address: 0x465988
// body: available
// range: 0x465988-0x465aff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4659a2 (push 0x465b00 followed by fs-segment stack chaining); handler 0x465b00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00465988(void)

{
  undefined1 *puVar1;
  LPCSTR pCVar2;
  undefined4 uVar3;
  HMODULE hModule;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar4;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_24;
  undefined1 local_20;
  DWORD local_1c;
  undefined1 local_18;
  undefined4 local_14;
  DWORD local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_8 = 0;
  puStack_30 = &LAB_00465b00;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar4 = &local_8;
  local_10 = GetCurrentProcessId();
  local_c = 0;
  FUN_0040e878(s_Delphi__8X_00465b14,&local_10,0,puVar4);
  FUN_00405330(&DAT_0078ae9c,local_8);
  pCVar2 = (LPCSTR)FUN_0040579c(DAT_0078ae9c);
  DAT_0078ae98 = GlobalAddAtomA(pCVar2);
  puVar4 = &local_14;
  local_24 = DAT_00788668;
  local_20 = 0;
  local_1c = GetCurrentThreadId();
  local_18 = 0;
  FUN_0040e878(s_ControlOfs__8X__8X_00465b28,&local_24,1,puVar4);
  FUN_00405330(&DAT_0078aea0,local_14);
  pCVar2 = (LPCSTR)FUN_0040579c(DAT_0078aea0);
  DAT_0078ae9a = GlobalAddAtomA(pCVar2);
  pCVar2 = (LPCSTR)FUN_0040579c(DAT_0078aea0);
  DAT_0078aea4 = RegisterWindowMessageA(pCVar2);
  DAT_0078aedc = FUN_004290d4(PTR_DAT_00426144,1);
  FUN_0046558c();
  DAT_0078ae8c = FUN_004653b4(PTR_DAT_00456bb0,1);
  uVar3 = FUN_00478068(PTR_PTR_004711cc,1,0);
  *(undefined4 *)PTR_DAT_007876e4 = uVar3;
  uVar3 = FUN_0047923c(PTR_PTR_00471420,1,0);
  *(undefined4 *)PTR_DAT_007870d0 = uVar3;
  FUN_0047afc4(*(undefined4 *)PTR_DAT_007870d0,1);
  FUN_00428244(PTR_DAT_00454814,&LAB_00457250,&LAB_00457240);
  hModule = GetModuleHandleA(s_USER32_00465b3c);
  if (hModule != (HMODULE)0x0) {
    DAT_00776d3c = GetProcAddress(hModule,s_AnimateWindow_00465b44);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00465b07;
  puStack_30 = (undefined1 *)0x465af7;
  FUN_004052dc(&local_14,uStack_34,puVar1);
  puStack_30 = (undefined1 *)0x465aff;
  FUN_004052dc(&local_8);
  return;
}

