// rea decompile_all
// name: FUN_0045f778
// address: 0x45f778
// body: available
// range: 0x45f778-0x45f839 inclusive
// range: 0x45f85c-0x45f862 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45f7cd (push 0x45f83a followed by fs-segment stack chaining); handler 0x45f83a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045f778(int param_1,int param_2)

{
  int iVar1;
  HWND hWndTo;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b8 [128];
  undefined4 uVar2;
  tagPOINT *lpPoints;
  UINT cPoints;
  undefined1 *puVar3;
  tagPOINT local_1c;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int local_c;
  undefined4 local_8;
  
  puVar3 = auStackY_b8 + 0xb4;
  if (*(int *)(param_2 + 0xc) != 0) {
    return;
  }
  iVar1 = *(int *)(param_2 + 4);
  local_1c.x = *(LONG *)(iVar1 + 0x44);
  local_1c.y = *(LONG *)(iVar1 + 0x48);
  uStack_14 = *(undefined4 *)(iVar1 + 0x4c);
  uStack_10 = *(undefined4 *)(iVar1 + 0x50);
  cPoints = 2;
  lpPoints = &local_1c;
  local_c = param_2;
  local_8 = param_1;
  hWndTo = (HWND)FUN_00460b1c(param_1);
  MapWindowPoints((HWND)0x0,hWndTo,lpPoints,cPoints);
  FUN_0045d374(local_8);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_b8 + 0x84;
  FUN_004045b4(*(undefined4 *)(*(int *)(local_c + 4) + 0x38),local_8,&local_1c);
  if ((*(char *)(local_8 + 0x1a7) != '\0') && (*(int *)(local_8 + 0x17c) != 0)) {
    iVar1 = *(int *)(local_c + 4);
    (**(code **)(**(int **)(local_8 + 0x17c) + 0x18))
              (*(int **)(local_8 + 0x17c),*(undefined4 *)(iVar1 + 0x38),
               *(undefined1 *)(iVar1 + 0x54),*(undefined4 *)(iVar1 + 0x58));
  }
  *in_FS_OFFSET = uVar2;
  FUN_0045d37c(local_8,uVar2,puVar3);
  return;
}

