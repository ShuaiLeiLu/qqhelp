// rea decompile_all
// name: FUN_00412250
// address: 0x412250
// body: available
// range: 0x412250-0x4123df inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00412250(undefined4 *param_1,LPCVOID param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  DWORD DVar2;
  int iVar3;
  HINSTANCE hInstance;
  UINT uID;
  CHAR *lpBuffer;
  undefined1 local_460 [256];
  undefined1 *local_360;
  undefined1 local_35c;
  undefined1 *local_358;
  undefined1 local_354;
  int local_350;
  undefined1 local_34c;
  undefined *local_348;
  undefined1 local_344;
  undefined *local_340;
  undefined1 local_33c;
  _MEMORY_BASIC_INFORMATION local_338;
  CHAR local_31a [256];
  CHAR local_21a [261];
  undefined1 local_115 [261];
  int local_10;
  undefined *local_c;
  undefined *local_8;
  
  VirtualQuery(param_2,&local_338,0x1c);
  if (local_338.State == 0x1000) {
    DVar2 = GetModuleFileNameA(local_338.AllocationBase,local_21a,0x105);
    if (DVar2 != 0) {
      local_10 = (int)param_2 - (int)local_338.AllocationBase;
      goto LAB_004122c5;
    }
  }
  GetModuleFileNameA(DAT_00788668,local_21a,0x105);
  local_10 = func_0x00412244(param_2);
LAB_004122c5:
  iVar3 = FUN_00413438(local_21a,0x5c);
  FUN_0040de20(local_115,iVar3 + 1,0x104);
  local_8 = &DAT_004123e0;
  local_c = &DAT_004123e0;
  cVar1 = FUN_00404544(param_1,PTR_DAT_0040ba38);
  if (cVar1 != '\0') {
    local_8 = (undefined *)FUN_0040579c(param_1[1]);
    iVar3 = FUN_0040ddbc(local_8);
    if ((iVar3 != 0) && (local_8[iVar3 + -1] != '.')) {
      local_c = &DAT_004123e4;
    }
  }
  iVar3 = 0x100;
  lpBuffer = local_31a;
  uID = *(UINT *)(PTR_PTR_007876ac + 4);
  hInstance = (HINSTANCE)FUN_00406c48(DAT_00788668);
  LoadStringA(hInstance,uID,lpBuffer,iVar3);
  FUN_004042fc(*param_1,local_460);
  local_360 = local_460;
  local_35c = 4;
  local_358 = local_115;
  local_354 = 6;
  local_350 = local_10;
  local_34c = 5;
  local_348 = local_8;
  local_344 = 6;
  local_340 = local_c;
  local_33c = 6;
  FUN_0040e82c(param_3,param_4,local_31a,4,&local_360);
  FUN_0040ddbc(param_3);
  return;
}

