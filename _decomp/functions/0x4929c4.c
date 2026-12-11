// rea decompile_all
// name: FUN_004929c4
// address: 0x4929c4
// body: available
// range: 0x4929c4-0x492af6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4929e9 (push 0x492af7 followed by fs-segment stack chaining); handler 0x492af7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004929c4(undefined4 *param_1,WPARAM param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  HWND pHVar3;
  undefined4 *in_FS_OFFSET;
  UINT UVar4;
  undefined4 uVar5;
  WPARAM WVar6;
  undefined1 **ppuVar7;
  int lParam;
  LPARAM LVar8;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 local_110;
  undefined1 local_10c [256];
  undefined1 *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_120 = auStack_7 + 3;
  local_110 = 0;
  puStack_124 = &LAB_00492af7;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  puVar1 = auStack_7 + 3;
  if (param_3 < (int)param_2) {
    FUN_004042fc(*param_1,local_10c);
    local_c = local_10c;
    local_8 = 4;
    ppuVar7 = &local_c;
    uVar5 = 0;
    FUN_004077e0(PTR_PTR_00786a94,&local_110);
    FUN_0041251c(PTR_DAT_00426080,1,local_110,uVar5,ppuVar7);
    FUN_00404c50();
    puVar1 = puStack_120;
  }
  puStack_120 = puVar1;
  if ((*(char *)(param_1 + 0x82) == '\0') &&
     (((((int)param_2 < 0 || (0xffff < (int)param_2)) || (param_3 < 0)) || (0xffff < param_3)))) {
    FUN_00492740();
  }
  if ((param_2 != param_1[0x83]) || (param_3 != param_1[0x84])) {
    cVar2 = FUN_00460e20(param_1);
    if (cVar2 != '\0') {
      if (*(char *)(param_1 + 0x82) == '\0') {
        LVar8 = FUN_00408af4(param_2,param_3);
        WVar6 = 0;
        UVar4 = 0x401;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar3,UVar4,WVar6,LVar8);
      }
      else {
        UVar4 = 0x406;
        WVar6 = param_2;
        lParam = param_3;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar3,UVar4,WVar6,lParam);
      }
      if ((int)param_2 < (int)param_1[0x83]) {
        LVar8 = 0;
        UVar4 = 0x402;
        WVar6 = param_2;
        pHVar3 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar3,UVar4,WVar6,LVar8);
      }
    }
    param_1[0x83] = param_2;
    param_1[0x84] = param_3;
  }
  puVar1 = puStack_120;
  *in_FS_OFFSET = uStack_128;
  puStack_120 = &LAB_00492afe;
  puStack_124 = (undefined1 *)0x492af6;
  FUN_004052dc(&local_110,uStack_128,puVar1);
  return;
}

