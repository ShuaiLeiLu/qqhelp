// rea decompile_all
// name: FUN_0047e670
// address: 0x47e670
// body: available
// range: 0x47e670-0x47e774 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47e68f (push 0x47e775 followed by fs-segment stack chaining); handler 0x47e775 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e670(int param_1,undefined4 param_2,char param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  LPCSTR pCVar3;
  HKEY pHVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  LPSTR lpClass;
  DWORD dwOptions;
  REGSAM RVar6;
  DWORD DVar7;
  LPSECURITY_ATTRIBUTES lpSecurityAttributes;
  HKEY *ppHVar8;
  DWORD *lpdwDisposition;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  DWORD local_14;
  int local_10;
  HKEY local_c;
  bool local_6;
  char local_5;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_0047e775;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_5 = param_3;
  FUN_00405374(&local_10,param_2);
  uVar2 = FUN_0047e4f0(local_10);
  if ((byte)uVar2 == 0) {
    FUN_0040583c(&local_10,1,1);
  }
  local_c = (HKEY)0x0;
  if ((local_5 == '\0') || (local_10 == 0)) {
    ppHVar8 = &local_c;
    RVar6 = *(REGSAM *)(param_1 + 0x18);
    DVar7 = 0;
    pCVar3 = (LPCSTR)FUN_0040579c(local_10);
    pHVar4 = (HKEY)FUN_0047e658(param_1,uVar2);
    iVar5 = RegOpenKeyExA(pHVar4,pCVar3,DVar7,RVar6,ppHVar8);
  }
  else {
    lpdwDisposition = &local_14;
    ppHVar8 = &local_c;
    lpSecurityAttributes = (LPSECURITY_ATTRIBUTES)0x0;
    RVar6 = *(REGSAM *)(param_1 + 0x18);
    dwOptions = 0;
    lpClass = (LPSTR)0x0;
    DVar7 = 0;
    pCVar3 = (LPCSTR)FUN_0040579c(local_10);
    pHVar4 = (HKEY)FUN_0047e658(param_1,uVar2);
    iVar5 = RegCreateKeyExA(pHVar4,pCVar3,DVar7,lpClass,dwOptions,RVar6,lpSecurityAttributes,ppHVar8
                            ,lpdwDisposition);
  }
  local_6 = iVar5 == 0;
  if (local_6) {
    if ((*(int *)(param_1 + 4) != 0 & (byte)uVar2) != 0) {
      FUN_0040565c(&local_10,3);
    }
    FUN_0047e634(param_1,local_c,local_10);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0047e77c;
  puStack_24 = (undefined1 *)0x47e774;
  FUN_004052dc(&local_10,uStack_28,puVar1);
  return;
}

