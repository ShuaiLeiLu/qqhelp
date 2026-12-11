// rea decompile_all
// name: FUN_0054bc84
// address: 0x54bc84
// body: available
// range: 0x54bc84-0x54c07d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054bc84(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  HWND hWnd;
  int *piVar4;
  int in_stack_00000004;
  tagRECT *lpRect;
  int local_44 [3];
  int local_38;
  tagRECT local_34;
  tagRECT local_24;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  piVar4 = (int *)(in_stack_00000004 + -4);
  if (*(int *)(*piVar4 + 8) == 0) {
    local_14 = FUN_004fb2ac(*(undefined4 *)(*piVar4 + 4));
    local_10 = FUN_004fb2f8(*(undefined4 *)(*piVar4 + 4));
    uVar1 = FUN_0054c1bc(*piVar4);
    if ((uVar1 & 1) == 1) {
      GetClientRect(*(HWND *)(*(int *)(*piVar4 + 4) + 0x54),&local_24);
      iVar3 = FUN_0055aa54(&local_24,0);
      if (*(int *)(*(int *)(*piVar4 + 4) + 0x168) < iVar3) {
        local_c = *(int *)(*(int *)(*piVar4 + 4) + 0x168) + local_14;
      }
      else if (*(int *)(in_stack_00000004 + -8) == 0) {
        local_c = FUN_0055aa54(&local_24,0);
        local_c = local_c + local_14;
      }
      else {
        iVar3 = FUN_0055aa54(&local_24,0);
        local_c = (iVar3 + local_14) -
                  (*(int *)(*(int *)(*piVar4 + 4) + 0x199) - *(int *)(in_stack_00000004 + -8));
      }
      iVar3 = FUN_0055aa68(&local_24,0);
      if (*(int *)(*(int *)(*piVar4 + 4) + 0x16c) < iVar3) {
        local_8 = *(int *)(*(int *)(*piVar4 + 4) + 0x16c) + local_10;
      }
      else if (*(int *)(in_stack_00000004 + -0xc) == 0) {
        local_8 = FUN_0055aa68(&local_24,0);
        local_8 = local_8 + local_10;
      }
      else {
        iVar3 = FUN_0055aa68(&local_24,0);
        local_8 = (iVar3 + local_10) -
                  (*(int *)(*(int *)(*piVar4 + 4) + 0x19d) - *(int *)(in_stack_00000004 + -0xc));
      }
    }
    else {
      FUN_0054bb70(*piVar4,local_44);
      local_14 = FUN_00530900(*piVar4);
      local_14 = local_44[0] + local_14;
      lpRect = &local_34;
      hWnd = (HWND)FUN_0054bb18(*piVar4);
      GetClientRect(hWnd,lpRect);
      local_c = FUN_0055aa54(&local_34,0);
      local_c = local_c + local_14;
      iVar3 = (**(code **)(**(int **)(*(int *)(*piVar4 + 0x34) + 0x4c) + 0x20))();
      iVar2 = FUN_00530900(*piVar4);
      FUN_0054bb70(*piVar4,local_44);
      local_8 = (iVar3 - iVar2) - local_38;
    }
  }
  else {
    local_14 = FUN_00539d90(*(int *)(*piVar4 + 8));
    local_10 = FUN_00539e28(*(undefined4 *)(*piVar4 + 8));
    uVar1 = FUN_0054c1bc(*piVar4);
    if (((uVar1 & 1) == 1) &&
       ((*(byte *)(*(int *)(*(int *)(*piVar4 + 8) + 0x264) + 0x2f4) & 4) == 0)) {
      iVar3 = *(int *)(*piVar4 + 8);
      iVar2 = FUN_00459bb4(*(undefined4 *)(iVar3 + 0x264));
      if (*(int *)(iVar3 + 0x218) < iVar2) {
        local_c = *(int *)(*(int *)(*piVar4 + 8) + 0x218) + local_14;
      }
      else if ((*(int *)(in_stack_00000004 + -8) == 0) ||
              (*(int *)(in_stack_00000004 + -8) <=
               *(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 8) + 0x264) + 0x74) + 0x14))) {
        local_c = FUN_00459bb4(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
        local_c = local_c + local_14;
      }
      else {
        iVar3 = FUN_00459bb4(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
        local_c = (iVar3 + local_14) -
                  (*(int *)(*(int *)(*(int *)(*piVar4 + 4) + 0x264) + 0x48) -
                  *(int *)(in_stack_00000004 + -8));
      }
      iVar3 = *(int *)(*piVar4 + 8);
      iVar2 = FUN_00459bf8(*(undefined4 *)(iVar3 + 0x264));
      if (*(int *)(iVar3 + 0x21c) < iVar2) {
        local_8 = *(int *)(*(int *)(*piVar4 + 8) + 0x21c) + local_10;
      }
      else if ((*(int *)(in_stack_00000004 + -0xc) == 0) ||
              (*(int *)(in_stack_00000004 + -0xc) <=
               *(int *)(*(int *)(*(int *)(*(int *)(*piVar4 + 8) + 0x264) + 0x74) + 0x10))) {
        local_8 = FUN_00459bf8(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
        local_8 = local_8 + local_10;
      }
      else {
        iVar3 = FUN_00459bf8(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
        local_8 = (iVar3 + local_10) -
                  (*(int *)(*(int *)(*(int *)(*piVar4 + 8) + 0x264) + 0x4c) -
                  *(int *)(in_stack_00000004 + -0xc));
      }
    }
    else {
      local_c = FUN_00459bb4(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
      local_c = local_c + local_14;
      local_8 = FUN_00459bf8(*(undefined4 *)(*(int *)(*piVar4 + 8) + 0x264));
      local_8 = local_8 + local_10;
      if (*(int *)(*(int *)(*piVar4 + 8) + 0x23c) != 0) {
        iVar3 = *(int *)(*(int *)(*(int *)(*piVar4 + 8) + 0x23c) + 0x80);
        if ((iVar3 != 0) && (*(char *)(iVar3 + 0x24) != '\0')) {
          iVar3 = FUN_004d7ad8(iVar3,1,0);
          local_c = local_c + iVar3;
        }
        iVar3 = *(int *)(*(int *)(*piVar4 + 8) + 0x23c);
        if ((*(int *)(iVar3 + 0x80) != 0) && (*(char *)(*(int *)(iVar3 + 0x7c) + 0x24) != '\0')) {
          iVar3 = FUN_004d7ad8(*(undefined4 *)(iVar3 + 0x7c),1,0);
          local_8 = local_8 + iVar3;
        }
      }
    }
    iVar3 = FUN_00539f1c(*(undefined4 *)(*piVar4 + 8));
    if (0 < iVar3) {
      uVar1 = FUN_0054c1bc(*piVar4);
      if ((uVar1 & 0x8000) != 0x8000) {
        iVar3 = FUN_00539f1c(*(undefined4 *)(*piVar4 + 8));
        iVar2 = FUN_0053a60c(*(undefined4 *)(*piVar4 + 8));
        local_10 = local_10 - iVar3 * iVar2;
      }
    }
  }
  CreateRectRgn(local_14,local_10,local_c,local_8);
  return;
}

