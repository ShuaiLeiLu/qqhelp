// rea decompile_all
// name: FUN_00692b28
// address: 0x692b28
// body: available
// range: 0x692b28-0x692c31 inclusive
// range: 0x692c39-0x692c3d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x692b72 (push 0x692c32 followed by fs-segment stack chaining); handler 0x692c32 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00692b28(int param_1)

{
  char cVar1;
  HWND hWnd;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_a0 [128];
  undefined4 uVar5;
  LPCSTR lpText;
  undefined4 uVar6;
  LPCSTR lpCaption;
  UINT uType;
  undefined1 *puVar7;
  
  puVar7 = auStackY_a0 + 0x9c;
  uType = 0x40144;
  lpCaption = &DAT_00692c40;
  lpText = &DAT_00692c48;
  hWnd = (HWND)FUN_00460b1c(param_1);
  iVar2 = MessageBoxA(hWnd,lpText,lpCaption,uType);
  if (iVar2 == 7) {
    return;
  }
  (**(code **)(**(int **)(param_1 + 0x308) + 100))(*(int **)(param_1 + 0x308),0);
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_a0 + 0x84;
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x22c),iVar4);
      cVar1 = FUN_00495eec();
      if (cVar1 != '\0') {
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x22c),iVar4);
        uVar5 = *(undefined4 *)(*(int *)(iVar3 + 0xc) + 4);
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x304) + 0x22c),iVar4);
        FUN_006a891c(*(undefined4 *)PTR_DAT_00786c48,**(undefined4 **)(iVar3 + 0xc),uVar5);
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_00692698(param_1,param_1);
  *in_FS_OFFSET = uVar6;
  FUN_006b7c94(*(undefined4 *)PTR_DAT_00786c48,0,puVar7);
  (**(code **)(**(int **)(param_1 + 0x308) + 100))(*(int **)(param_1 + 0x308),1);
  return;
}

