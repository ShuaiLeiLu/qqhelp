// rea decompile_all
// name: FUN_0046a64c
// address: 0x46a64c
// body: available
// range: 0x46a64c-0x46a8a6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46a66f (push 0x46a8a7 followed by fs-segment stack chaining); handler 0x46a8a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046a64c(int param_1,HMENU param_2,byte param_3)

{
  undefined1 *puVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  DWORD DVar5;
  LPCSTR pCVar6;
  UINT_PTR uIDNewItem;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_44;
  MENUITEMINFOA local_3d;
  byte local_d;
  undefined4 local_c;
  byte local_5;
  
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  local_44 = 0;
  local_c = 0;
  puStack_58 = &LAB_0046a8a7;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_5 = param_3;
  if (*(char *)(param_1 + 0x3e) == '\0') goto LAB_0046a889;
  FUN_00405374(&local_c,*(undefined4 *)(param_1 + 0x30));
  iVar4 = FUN_0046c608(param_1);
  if (iVar4 < 1) {
    if (*(short *)(param_1 + 0x60) != 0) {
      iVar4 = *(int *)(param_1 + 100);
      if ((iVar4 != 0) && (*(int *)(iVar4 + 100) == 0)) {
        cVar2 = FUN_00404544(*(undefined4 *)(iVar4 + 4),PTR_PTR_00469508);
        if (cVar2 != '\0') goto LAB_0046a6e8;
      }
      FUN_00469cb0(*(undefined2 *)(param_1 + 0x60),&local_44);
      FUN_0040565c(&local_c,3);
    }
  }
  else {
    local_3d.hSubMenu = (HMENU)FUN_0046ab5c(param_1);
  }
LAB_0046a6e8:
  DVar5 = GetVersion();
  uVar3 = (ushort)DVar5 & 0xff;
  bVar8 = uVar3 == 4;
  if (uVar3 < 4) {
    FUN_004056e8(*(undefined4 *)(param_1 + 0x30),&DAT_0046a8cc);
    uVar7 = *(uint *)(&DAT_00776f10 + (bVar8 & 0x7f) * 4) |
            *(uint *)(&DAT_00776f04 + (uint)*(byte *)(param_1 + 0x48) * 4) |
            *(uint *)(&DAT_00776ef4 + (uint)*(byte *)(param_1 + 0x38) * 4) |
            *(uint *)(&DAT_00776efc + (uint)*(byte *)(param_1 + 0x39) * 4);
    iVar4 = FUN_0046c608(param_1);
    if (iVar4 < 1) {
      pCVar6 = (LPCSTR)FUN_0040579c(local_c);
      InsertMenuA(param_2,0xffffffff,uVar7 | 0x400,(uint)*(ushort *)(param_1 + 0x50),pCVar6);
      puVar1 = puStack_54;
    }
    else {
      pCVar6 = (LPCSTR)FUN_0040579c(*(undefined4 *)(param_1 + 0x30));
      uIDNewItem = FUN_0046ab5c(param_1);
      InsertMenuA(param_2,0xffffffff,uVar7 | 0x410,uIDNewItem,pCVar6);
      puVar1 = puStack_54;
    }
    goto LAB_0046a889;
  }
  local_3d.cbSize = 0x2c;
  local_3d.fMask = 0x3f;
  iVar4 = thunk_FUN_0046cbc8(param_1);
  if (iVar4 == 0) {
LAB_0046a728:
    if (*(int *)(param_1 + 0x4c) != 0) {
      cVar2 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x1c))();
      bVar8 = 1;
      if (cVar2 == '\0') goto LAB_0046a73e;
    }
    local_d = 0;
    bVar8 = 1;
  }
  else {
    bVar8 = 0;
    if (*(char *)(iVar4 + 0x40) == '\0') {
      iVar4 = FUN_0046c1e0(param_1);
      bVar8 = 0;
      if (iVar4 == 0) goto LAB_0046a728;
    }
LAB_0046a73e:
    local_d = 1;
  }
  FUN_004056e8(*(undefined4 *)(param_1 + 0x30),&DAT_0046a8cc);
  local_3d.fType =
       *(uint *)(&DAT_00776f44 + (bVar8 & 0x7f) * 4) |
       *(uint *)(&DAT_00776f3c + (uint)*(byte *)(param_1 + 0x3d) * 4) |
       *(uint *)(&DAT_00776f18 + (uint)*(byte *)(param_1 + 0x48) * 4) |
       *(uint *)(&DAT_00776f4c + (uint)local_5 * 4) | *(uint *)(&DAT_00776f54 + (uint)local_d * 4);
  local_3d.fState =
       *(uint *)(&DAT_00776f24 + (uint)*(byte *)(param_1 + 0x38) * 4) |
       *(uint *)(&DAT_00776f34 + (uint)*(byte *)(param_1 + 0x39) * 4) |
       *(uint *)(&DAT_00776f2c + (uint)*(byte *)(param_1 + 0x3a) * 4);
  local_3d.wID = (UINT)*(ushort *)(param_1 + 0x50);
  local_3d.hSubMenu = (HMENU)0x0;
  local_3d.hbmpChecked = (HBITMAP)0x0;
  local_3d.hbmpUnchecked = (HBITMAP)0x0;
  local_3d.dwTypeData = (LPSTR)FUN_0040579c(local_c);
  iVar4 = FUN_0046c608(param_1);
  if (0 < iVar4) {
    local_3d.hSubMenu = (HMENU)FUN_0046ab5c(param_1);
  }
  InsertMenuItemA(param_2,0xffffffff,-1,&local_3d);
  puVar1 = puStack_54;
LAB_0046a889:
  puStack_54 = puVar1;
  puVar1 = puStack_54;
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_0046a8ae;
  puStack_58 = (undefined1 *)0x46a89e;
  FUN_004052dc(&local_44,uStack_5c,puVar1);
  puStack_58 = (undefined1 *)0x46a8a6;
  FUN_004052dc(&local_c);
  return;
}

