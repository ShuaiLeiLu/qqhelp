// rea decompile_all
// name: FUN_0047e794
// address: 0x47e794
// body: available
// range: 0x47e794-0x47e92d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47e7b0 (push 0x47e92e followed by fs-segment stack chaining); handler 0x47e92e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e794(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  LPCSTR pCVar3;
  HKEY pHVar4;
  LSTATUS LVar5;
  byte bVar6;
  undefined4 *in_FS_OFFSET;
  DWORD DVar7;
  REGSAM RVar8;
  HKEY *ppHVar9;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  HKEY local_c;
  undefined1 local_5;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_20 = &LAB_0047e92e;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_00405374(&local_10,param_2);
  uVar2 = FUN_0047e4f0(local_10);
  bVar6 = (byte)uVar2;
  if (bVar6 == 0) {
    FUN_0040583c(&local_10,1,1);
  }
  local_c = (HKEY)0x0;
  ppHVar9 = &local_c;
  RVar8 = 0x20019;
  DVar7 = 0;
  pCVar3 = (LPCSTR)FUN_0040579c(local_10);
  pHVar4 = (HKEY)FUN_0047e658(param_1,uVar2);
  LVar5 = RegOpenKeyExA(pHVar4,pCVar3,DVar7,RVar8,ppHVar9);
  local_5 = LVar5 == 0;
  if ((bool)local_5) {
    *(undefined4 *)(param_1 + 0x18) = 0x20019;
    if ((*(int *)(param_1 + 4) != 0 & bVar6) != 0) {
      FUN_0040565c(&local_10,3);
    }
    FUN_0047e634(param_1,local_c,local_10);
  }
  else {
    ppHVar9 = &local_c;
    RVar8 = 0x20009;
    DVar7 = 0;
    pCVar3 = (LPCSTR)FUN_0040579c(local_10);
    pHVar4 = (HKEY)FUN_0047e658(param_1,uVar2);
    LVar5 = RegOpenKeyExA(pHVar4,pCVar3,DVar7,RVar8,ppHVar9);
    local_5 = LVar5 == 0;
    if ((bool)local_5) {
      *(undefined4 *)(param_1 + 0x18) = 0x20009;
      if ((*(int *)(param_1 + 4) != 0 & bVar6) != 0) {
        FUN_0040565c(&local_10,3);
      }
      FUN_0047e634(param_1,local_c,local_10);
    }
    else {
      ppHVar9 = &local_c;
      RVar8 = 1;
      DVar7 = 0;
      pCVar3 = (LPCSTR)FUN_0040579c(local_10);
      pHVar4 = (HKEY)FUN_0047e658(param_1,uVar2);
      LVar5 = RegOpenKeyExA(pHVar4,pCVar3,DVar7,RVar8,ppHVar9);
      local_5 = LVar5 == 0;
      if ((bool)local_5) {
        *(undefined4 *)(param_1 + 0x18) = 1;
        if ((*(int *)(param_1 + 4) != 0 & bVar6) != 0) {
          FUN_0040565c(&local_10,3);
        }
        FUN_0047e634(param_1,local_c,local_10);
      }
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0047e935;
  puStack_20 = (undefined1 *)0x47e92d;
  FUN_004052dc(&local_10,uStack_24,puVar1);
  return;
}

