// rea decompile_all
// name: FUN_0054c3fc
// address: 0x54c3fc
// body: available
// range: 0x54c3fc-0x54c54d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54c419 (push 0x54c54e followed by fs-segment stack chaining); handler 0x54c54e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054c3fc(int param_1,LPRECT param_2)

{
  undefined1 *puVar1;
  HWND hWnd;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  LPRECT lpRect;
  undefined4 uVar6;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0054c54e;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (*(int *)(param_1 + 0x48) == 0) {
    GetWindowRect(*(HWND *)(param_1 + 0x50),param_2);
  }
  else {
    lpRect = param_2;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x48) + 0x18));
    GetWindowRect(hWnd,lpRect);
  }
  FUN_00407c24(param_2,*(undefined4 *)(*(int *)(param_1 + 0x54) + 8),
               *(undefined4 *)(*(int *)(param_1 + 0x54) + 0xc));
  iVar2 = FUN_0054cb9c(param_1);
  if (iVar2 != 0) {
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    iVar5 = *(int *)(*(int *)(param_1 + 0x54) + 4);
    FUN_0040565c(&local_c,3,iVar5,&DAT_0054c574,&DAT_0054c564,
                 *(undefined4 *)(*(int *)(iVar3 + 0x788c) + 8 + iVar5 * 0x38));
    uVar6 = local_c;
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    local_8 = FUN_0056725c(uVar4,s_GLOBALINFO_0054c580,uVar6);
    if (local_8 < 0) {
      iVar2 = 0;
    }
    else {
      param_2->left = param_2->left - iVar2;
      param_2->top = param_2->top - iVar2;
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
      iVar5 = FUN_0055aa54(*(int *)(iVar5 + 0x788c) + 0xc + local_8 * 0x38,0);
      param_2->right = iVar5 + param_2->left;
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
      iVar5 = FUN_0055aa68(*(int *)(iVar5 + 0x788c) + 0xc + local_8 * 0x38,0);
      param_2->bottom = iVar5 + param_2->top;
    }
  }
  if (iVar2 == 0) {
    iVar2 = FUN_0055aa54(*(int *)(param_1 + 0x54) + 8,1);
    param_2->right = iVar2 + param_2->left;
    iVar2 = FUN_0055aa68(*(int *)(param_1 + 0x54) + 8,1);
    param_2->bottom = iVar2 + param_2->top;
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0054c555;
  puStack_20 = (undefined1 *)0x54c54d;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

