// rea decompile_all
// name: FUN_00479558
// address: 0x479558
// body: available
// range: 0x479558-0x4796f8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x479571 (push 0x4796f9 followed by fs-segment stack chaining); handler 0x4796f9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00479558(int param_1)

{
  undefined1 *puVar1;
  ATOM AVar2;
  undefined4 uVar3;
  BOOL BVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  LPARAM lParam;
  LONG dwNewLong;
  HMENU hMenu;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar8;
  HINSTANCE pHVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_30;
  tagWNDCLASSA local_2c;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  puStack_3c = &LAB_004796f9;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if ((*(char *)(param_1 + 0xa4) == '\0') &&
     (puVar1 = (undefined1 *)((int)register0x00000010 + -4), *PTR_DAT_007872a0 == '\0')) {
    uVar3 = FUN_00433370();
    *(undefined4 *)(param_1 + 0x40) = uVar3;
    PTR_DefWindowProcA_00777080 = DefWindowProcA;
    BVar4 = GetClassInfoA(DAT_00788668,PTR_s_TApplication_007770a0,&local_2c);
    if (BVar4 == 0) {
      _DAT_0077708c = DAT_00788668;
      AVar2 = RegisterClassA((WNDCLASSA *)&DAT_0077707c);
      if (AVar2 == 0) {
        FUN_004077e0(PTR_PTR_0078674c,&local_30);
        FUN_004124e0(PTR_DAT_00426024,1,local_30);
        FUN_00404c50();
      }
    }
    uVar3 = 0;
    (**(code **)PTR_DAT_00786acc)();
    uVar5 = (**(code **)PTR_DAT_00786acc)();
    iVar6 = (int)uVar5 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
    }
    uVar13 = 0;
    uVar12 = 0;
    uVar11 = 0;
    uVar10 = 0;
    uVar8 = 0;
    pHVar9 = DAT_00788668;
    uVar7 = FUN_0040579c(*(undefined4 *)(param_1 + 0x8c));
    uVar3 = FUN_00408c38(PTR_s_TApplication_007770a0,uVar7,0x84ca0000,uVar8,pHVar9,uVar10,uVar11,
                         uVar12,uVar13,iVar6,uVar3);
    *(undefined4 *)(param_1 + 0x30) = uVar3;
    FUN_004052dc(param_1 + 0x8c);
    *(undefined1 *)(param_1 + 0xa4) = 1;
    SetWindowLongA(*(HWND *)(param_1 + 0x30),-4,*(LONG *)(param_1 + 0x40));
    if (*PTR_DAT_00786cf4 != '\0') {
      lParam = FUN_0047a1f0(param_1);
      SendMessageA(*(HWND *)(param_1 + 0x30),0x80,1,lParam);
      dwNewLong = FUN_0047a1f0(param_1);
      SetClassLongA(*(HWND *)(param_1 + 0x30),-0xe,dwNewLong);
    }
    hMenu = GetSystemMenu(*(HWND *)(param_1 + 0x30),0);
    DeleteMenu(hMenu,0xf030,0);
    DeleteMenu(hMenu,0xf000,0);
    puVar1 = puStack_38;
    if (*PTR_DAT_00786cf4 != '\0') {
      DeleteMenu(hMenu,0xf010,0);
      puVar1 = puStack_38;
    }
  }
  puStack_38 = puVar1;
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00479700;
  puStack_3c = (undefined1 *)0x4796f8;
  FUN_004052dc(&local_30,uStack_40,puVar1);
  return;
}

