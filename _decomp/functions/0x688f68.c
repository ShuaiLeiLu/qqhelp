// rea decompile_all
// name: FUN_00688f68
// address: 0x688f68
// body: available
// range: 0x688f68-0x6890ed inclusive
// range: 0x6890f5-0x6890f9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x688fb2 (push 0x6890ee followed by fs-segment stack chaining); handler 0x6890ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00688f68(int param_1)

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
  lpCaption = &DAT_006890fc;
  lpText = &DAT_00689104;
  hWnd = (HWND)FUN_00460b1c(param_1);
  iVar2 = MessageBoxA(hWnd,lpText,lpCaption,uType);
  if (iVar2 == 7) {
    return;
  }
  (**(code **)(**(int **)(param_1 + 0x360) + 100))(*(int **)(param_1 + 0x360),0);
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_a0 + 0x84;
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c));
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c),iVar4);
      cVar1 = FUN_00495eec();
      if (cVar1 != '\0') {
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c),iVar4);
        uVar5 = *(undefined4 *)(*(int *)(iVar3 + 0xc) + 4);
        iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c),iVar4);
        FUN_00714760(*(undefined4 *)PTR_DAT_0078692c,*(undefined4 *)**(undefined4 **)(iVar3 + 0xc),
                     uVar5);
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c));
  iVar2 = iVar2 + -1;
  if (-1 < iVar2) {
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c),iVar2);
      cVar1 = FUN_00495eec();
      if (cVar1 != '\0') {
        FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x34c) + 0x22c),iVar2);
        FUN_00495eb4();
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  *in_FS_OFFSET = uVar6;
  FUN_00688d08(param_1,param_1,puVar7);
  (**(code **)(**(int **)(param_1 + 0x360) + 100))(*(int **)(param_1 + 0x360),1);
  FUN_0072bc60(*(undefined4 *)PTR_DAT_0078692c,0);
  *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x657) = 0;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x354),0);
  return;
}

