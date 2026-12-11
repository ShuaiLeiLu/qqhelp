// rea decompile_all
// name: FUN_00474a8c
// address: 0x474a8c
// body: available
// range: 0x474a8c-0x474c51 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x474aa9 (push 0x474c52 followed by fs-segment stack chaining); handler 0x474c52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00474a8c(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  HMENU pHVar4;
  HWND pHVar5;
  HMENU pHVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_00474c52;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if ((param_2 != 0) && (iVar3 = FUN_00478314(DAT_0078af30), puVar1 = puStack_24, -1 < iVar3 + -1))
  {
    iVar7 = 0;
    local_8 = iVar3;
    do {
      iVar3 = FUN_00478300(DAT_0078af30,iVar7);
      if ((param_2 == *(int *)(iVar3 + 0x248)) &&
         (iVar3 = FUN_00478300(DAT_0078af30,iVar7), param_1 != iVar3)) {
        local_10 = *(undefined4 *)(param_2 + 8);
        local_c = 0xb;
        puVar9 = &local_10;
        uVar8 = 0;
        FUN_004077e0(PTR_PTR_00786920,&local_14);
        FUN_0041251c(PTR_DAT_00426080,1,local_14,uVar8,puVar9);
        FUN_00404c50();
      }
      iVar7 = iVar7 + 1;
      local_8 = local_8 + -1;
      puVar1 = puStack_24;
    } while (local_8 != 0);
  }
  puStack_24 = puVar1;
  if (*(int *)(param_1 + 0x248) != 0) {
    FUN_0046e25c(*(int *)(param_1 + 0x248),0);
  }
  if (((*(byte *)(param_1 + 0x1c) & 8) != 0) ||
     ((param_2 != 0 && ((*(byte *)(param_2 + 0x1c) & 8) != 0)))) {
    param_2 = 0;
  }
  *(int *)(param_1 + 0x248) = param_2;
  if ((param_2 == 0) ||
     ((FUN_00432398(param_2,param_1), (*(byte *)(param_1 + 0x1c) & 0x10) == 0 &&
      (*(char *)(param_1 + 0x229) == '\x03')))) {
    cVar2 = FUN_00460e20(param_1);
    if (cVar2 != '\0') {
      pHVar4 = (HMENU)0x0;
      pHVar5 = (HWND)FUN_00460b1c(param_1);
      SetMenu(pHVar5,pHVar4);
    }
  }
  else if (((*(char *)(*(int *)(param_1 + 0x248) + 0x5c) == '\0') &&
           (*(char *)(param_1 + 0x22f) != '\x01')) || ((*(byte *)(param_1 + 0x1c) & 0x10) != 0)) {
    cVar2 = FUN_00460e20(param_1);
    if (cVar2 != '\0') {
      pHVar4 = (HMENU)(**(code **)(**(int **)(param_1 + 0x248) + 0x34))();
      pHVar5 = (HWND)FUN_00460b1c(param_1);
      pHVar6 = GetMenu(pHVar5);
      if (pHVar4 != pHVar6) {
        pHVar4 = (HMENU)(**(code **)(**(int **)(param_1 + 0x248) + 0x34))();
        pHVar5 = (HWND)FUN_00460b1c(param_1);
        SetMenu(pHVar5,pHVar4);
      }
      uVar8 = FUN_00460b1c(param_1);
      FUN_0046e25c(param_2,uVar8);
    }
  }
  else if ((*(char *)(param_1 + 0x22f) != '\x01') && (cVar2 = FUN_00460e20(param_1), cVar2 != '\0'))
  {
    pHVar4 = (HMENU)0x0;
    pHVar5 = (HWND)FUN_00460b1c(param_1);
    SetMenu(pHVar5,pHVar4);
  }
  if (*(char *)(param_1 + 0x22e) != '\0') {
    FUN_00475b58(param_1,1);
  }
  FUN_004749c4(param_1);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00474c59;
  puStack_28 = (undefined1 *)0x474c51;
  FUN_004052dc(&local_14,uStack_2c,puVar1);
  return;
}

