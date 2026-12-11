// rea decompile_all
// name: FUN_0051972c
// address: 0x51972c
// body: available
// range: 0x51972c-0x519958 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x519752 (push 0x519959 followed by fs-segment stack chaining); handler 0x519959 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051972c(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  WPARAM wParam;
  HWND pHVar3;
  LRESULT LVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int cx;
  UINT UVar8;
  LPARAM lParam;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 local_34 [8];
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = *param_2;
  local_c = param_2[1];
  puStack_44 = (undefined1 *)0x519747;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_48 = &LAB_00519959;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  if ((*(int *)PTR_DAT_007866b4 == 0) || (*(char *)(*(int *)PTR_DAT_007866b4 + 0x55) == '\0')) {
    puStack_44 = local_34 + 0x30;
    if (local_8 != 0) {
      puStack_44 = local_34 + 0x30;
      piVar2 = (int *)(**(code **)(*(int *)PTR_PTR_007872d0 + 0x2c))(*(int *)PTR_PTR_007872d0,1,0);
      FUN_0045a0d0(piVar2,0);
      FUN_0045a350(piVar2,0xff000018);
      uStack_50 = 0;
      (**(code **)(*piVar2 + 0xd8))(piVar2,800,local_8,&local_24);
      FUN_00407c24(&local_24,local_10 + 8,local_c + 0x10);
      FUN_005199cc(&local_10,local_34);
      if (local_2c < local_1c) {
        FUN_00407c24(&local_24,local_2c - local_1c,0);
      }
      if (local_28 < local_18) {
        FUN_00407c24(&local_24,0,local_28 - local_18);
      }
      lParam = 0;
      wParam = FUN_00408bc8(0,7);
      UVar8 = 0xa100;
      pHVar3 = (HWND)FUN_00460b1c(piVar2);
      LVar4 = SendMessageA(pHVar3,UVar8,wParam,lParam);
      if (LVar4 == 1) {
        (**(code **)(*piVar2 + 0xd0))(piVar2,&local_24,local_8);
      }
      else {
        FUN_0045a1e0(piVar2,local_8);
        local_18 = local_18 + 4;
        FUN_0045e218(piVar2,*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x30));
        uVar5 = FUN_0055aa54(&local_24,1);
        uVar6 = FUN_0055aa68(&local_24,1);
        (**(code **)(*piVar2 + 0x84))(piVar2,local_24,local_20,uVar6,uVar5);
        UVar8 = 0x213;
        iVar7 = piVar2[0x13];
        cx = piVar2[0x12];
        hWndInsertAfter = (HWND)0xffffffff;
        pHVar3 = (HWND)FUN_00460b1c(piVar2);
        SetWindowPos(pHVar3,hWndInsertAfter,local_24,local_20,cx,iVar7,UVar8);
        iVar7 = FUN_0040559c(local_8);
        if ((iVar7 < 100) && (*(int *)PTR_DAT_00787078 != 0)) {
          SystemParametersInfoA(0x1016,0,&local_14,0);
          if (local_14 != 0) {
            SystemParametersInfoA(0x1018,0,&local_14,0);
            if (local_14 != 0) {
              FUN_00460b1c(piVar2);
              (**(code **)PTR_DAT_00787078)();
            }
          }
        }
        iVar7 = 4;
        pHVar3 = (HWND)FUN_00460b1c(piVar2);
        ShowWindow(pHVar3,iVar7);
        (**(code **)(*piVar2 + 0x7c))();
      }
    }
  }
  else {
    uStack_50 = CONCAT22((short)((uint)*(int *)PTR_DAT_007870d0 >> 0x10),
                         *(undefined2 *)(*(int *)PTR_DAT_007870d0 + 0x74));
    puStack_44 = local_34 + 0x30;
    FUN_004c66f0(*(undefined4 *)PTR_DAT_007866b4,&local_10,local_8);
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_00519960;
  uStack_4c = 0x519958;
  FUN_004052dc(&local_8,uStack_50,puVar1);
  return;
}

