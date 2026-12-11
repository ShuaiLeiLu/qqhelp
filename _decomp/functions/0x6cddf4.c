// rea decompile_all
// name: FUN_006cddf4
// address: 0x6cddf4
// body: available
// range: 0x6cddf4-0x6ce002 inclusive
// range: 0x6ce01b-0x6ce057 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cde11 (push 0x6ce0d6 followed by fs-segment stack chaining); handler 0x6ce0d6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cde1f (push 0x6ce069 followed by fs-segment stack chaining); handler 0x6ce069 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cde3e (push 0x6ce058 followed by fs-segment stack chaining); handler 0x6ce058 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cded2 (push 0x6ce003 followed by fs-segment stack chaining); handler 0x6ce003 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cddf4(void)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  HWND hWnd;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStackY_48;
  UINT Msg;
  undefined4 uVar7;
  WPARAM wParam;
  LPARAM lParam;
  undefined1 auStack_32 [2];
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_c;
  undefined1 local_8 [4];
  
  local_1c = local_8 + 4;
  local_28 = local_8 + 4;
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_006ce0d6;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_2c = &LAB_006ce069;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  piVar1 = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_32 + -10;
  FUN_004055e8(&local_1c,DAT_0078db9c,s_xml_NCaddon_xml_006ce0ec);
  (**(code **)(*piVar1 + 0x54))(piVar1,local_1c);
  if (*(int *)PTR_DAT_007866f4 == 0) {
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_007866f4 = uVar2;
  }
  (**(code **)(**(int **)PTR_DAT_007866f4 + 8))();
  uVar2 = FUN_0058f038(piVar1);
  piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
  iVar5 = (**(code **)(*piVar3 + 0x34))();
  if (-1 < iVar5 + -1) {
    local_c = 0;
    do {
      puVar4 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_006eb570);
      uVar6 = 1;
      uStackY_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStackY_48;
      uVar2 = FUN_0058f038(piVar1);
      piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
      piVar3 = (int *)(**(code **)(*piVar3 + 0x38))(piVar3,local_c);
      (**(code **)(*piVar3 + 0x14))(piVar3,&local_20);
      FUN_004056e8(local_20,s_collection_006ce120);
      if ((bool)uVar6) {
        *in_FS_OFFSET = uStackY_48;
      }
      else {
        uVar2 = FUN_0058f038(piVar1);
        piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
        piVar3 = (int *)FUN_00589434(uVar2,&DAT_006ce134);
        uVar2 = (**(code **)(*piVar3 + 0x100))();
        *puVar4 = uVar2;
        uVar2 = FUN_0058f038(piVar1);
        piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
        uVar2 = FUN_00589434(uVar2,&DAT_006ce140);
        FUN_00589674(uVar2,&local_24);
        FUN_00405564(puVar4 + 1,local_24);
        uVar2 = FUN_0058f038(piVar1);
        piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
        piVar3 = (int *)FUN_00589434(uVar2,&DAT_006ce150);
        uVar2 = (**(code **)(*piVar3 + 0x100))();
        puVar4[2] = uVar2;
        uVar2 = FUN_0058f038(piVar1);
        piVar3 = (int *)FUN_00589780(uVar2,s_cardsGameRewards_006ce104);
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
        uVar2 = FUN_00589434(uVar2,&DAT_006ce15c);
        FUN_00589674(uVar2,&local_28);
        FUN_00405564(puVar4 + 3,local_28);
        FUN_00428b94(*(undefined4 *)PTR_DAT_007866f4,puVar4);
        *in_FS_OFFSET = uStackY_48;
      }
      local_c = local_c + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uVar7;
  FUN_004043ac(piVar1,uVar7,local_8 + 4);
  lParam = 0;
  wParam = 0;
  Msg = 0x7f0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  uStackY_48 = 0x6ce057;
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

