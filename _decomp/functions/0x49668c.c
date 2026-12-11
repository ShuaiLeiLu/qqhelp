// rea decompile_all
// name: FUN_0049668c
// address: 0x49668c
// body: available
// range: 0x49668c-0x49680c inclusive
// range: 0x49684a-0x49684f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4967d6 (push 0x49680d followed by fs-segment stack chaining); handler 0x49680d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049668c(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  HWND pHVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b0 [128];
  UINT UVar7;
  WPARAM WVar8;
  LPARAM LVar9;
  
  if (param_2 == '\0') {
    if (*(int *)(param_1 + 8) == 0) {
      FUN_00499a00(*(int *)(param_1 + 4),*(undefined1 *)(*(int *)(param_1 + 4) + 0x288));
      iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(param_1 + 4) + 0x23c));
      if (-1 < iVar2 + -1) {
        iVar6 = 0;
        do {
          iVar3 = FUN_00495824(*(undefined4 *)(*(int *)(param_1 + 4) + 0x23c),iVar6);
          if (*(int *)(iVar3 + 0x20) < 0) {
            FUN_00495680(iVar3,*(int *)(iVar3 + 0x20));
            *(undefined4 *)(iVar3 + 0x20) = 0;
          }
          iVar6 = iVar6 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      *(undefined1 *)(param_1 + 0xc) = 1;
      uVar4 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_b0 + 0x90;
      LVar9 = 0;
      WVar8 = 1;
      UVar7 = 0xb;
      pHVar5 = (HWND)FUN_00496584(param_1);
      SendMessageA(pHVar5,UVar7,WVar8,LVar9);
      (**(code **)(**(int **)(param_1 + 4) + 0x7c))();
      *in_FS_OFFSET = uVar4;
      *(undefined1 *)(param_1 + 0xc) = 0;
      return;
    }
  }
  else {
    iVar2 = *(int *)(param_1 + 4);
    *(undefined1 *)(iVar2 + 0x288) = *(undefined1 *)(iVar2 + 0x229);
    FUN_00499a00(iVar2,0);
    iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(param_1 + 4) + 0x23c));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        iVar3 = FUN_00495824(*(undefined4 *)(*(int *)(param_1 + 4) + 0x23c),iVar6);
        if (*(int *)(iVar3 + 0x24) < 0) {
          *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x24);
          uVar4 = FUN_0049564c(iVar3);
          *(undefined4 *)(iVar3 + 0x24) = uVar4;
          FUN_004954f4(iVar3);
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    LVar9 = 0;
    WVar8 = 0;
    UVar7 = 0xb;
    pHVar5 = (HWND)FUN_00496584(param_1);
    SendMessageA(pHVar5,UVar7,WVar8,LVar9);
    cVar1 = FUN_00498230(*(undefined4 *)(param_1 + 4));
    if (cVar1 != '\0') {
      cVar1 = FUN_0049823c(*(undefined4 *)(param_1 + 4));
      if (cVar1 != '\0') {
        SendMessageA(*(HWND *)(*(int *)(param_1 + 4) + 0x264),0xb,0,0);
      }
    }
  }
  return;
}

