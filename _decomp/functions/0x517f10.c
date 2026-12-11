// rea decompile_all
// name: FUN_00517f10
// address: 0x517f10
// body: available
// range: 0x517f10-0x518229 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00517f10(int *param_1,int *param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  int y1;
  int x1;
  HDC pHVar2;
  HDC pHVar3;
  undefined4 uVar4;
  HWND pHVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  UINT Msg;
  undefined4 uVar10;
  DWORD rop;
  undefined1 *puVar11;
  tagRECT *lpRect;
  LPARAM lParam;
  undefined1 local_68 [16];
  undefined4 local_58;
  undefined4 local_54;
  int local_50;
  int local_4c;
  char local_28;
  undefined1 local_27;
  undefined4 local_24;
  tagRECT local_20;
  int local_10;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  if (((param_4 == 0) && (param_2[0xc] != 0)) && (*(char *)((int)param_2 + 0x57) == '\0')) {
    local_24 = 0;
    local_27 = 0;
    FUN_0050c97c(&local_58,param_2[0xc],0);
    if (local_28 == '\x02') {
      rop = 0xcc0020;
      y1 = local_4c + param_2[0x11];
      x1 = local_50 + param_2[0x10];
      FUN_0043b8dc(local_58);
      pHVar2 = (HDC)FUN_00436ed0();
      iVar6 = param_2[0x13];
      iVar9 = param_2[0x12];
      FUN_0043b8dc(local_8);
      pHVar3 = (HDC)FUN_00436ed0();
      BitBlt(pHVar3,param_3,param_5,iVar9,iVar6,pHVar2,x1,y1,rop);
    }
    else {
      FUN_00407b64(param_3,param_5,param_2[0x12],local_68,param_2[0x13]);
      puVar11 = local_68;
      FUN_0043b8dc(local_8);
      uVar4 = FUN_00436ed0();
      FUN_00510860(uVar4,puVar11,local_54);
    }
  }
  else {
    FUN_0043b8dc(param_1);
    pHVar2 = (HDC)FUN_00436ed0();
    if ((param_4 == 0) || (*(int *)(param_4 + 0x280) == 0)) {
      lpRect = &local_20;
      pHVar5 = (HWND)FUN_00460b1c(param_2);
      GetWindowRect(pHVar5,lpRect);
      IntersectClipRect(pHVar2,0,0,param_2[0x12],param_2[0x13]);
    }
    cVar1 = FUN_00404544(param_2,PTR_LAB_00455f20);
    if (cVar1 == '\0') {
      FUN_0051ca00(param_2,0x26,pHVar2);
      FUN_0045b388(param_2,0x317,pHVar2,0);
      FUN_0051ca00(param_2,0x26,0);
    }
    else {
      cVar1 = FUN_00404544(param_2,PTR_PTR_004701fc);
      if ((cVar1 != '\0') && (*(char *)((int)param_2 + 0x22f) == '\x02')) {
        iVar6 = FUN_0047474c(param_2);
        if (-1 < iVar6 + -1) {
          iVar9 = 0;
          local_10 = iVar6;
          do {
            local_c = SaveDC(pHVar2);
            iVar6 = FUN_00474798(param_2,iVar9);
            uVar4 = *(undefined4 *)(iVar6 + 0x44);
            iVar6 = FUN_00474798(param_2,iVar9);
            FUN_00458aec(pHVar2,*(undefined4 *)(iVar6 + 0x40),uVar4);
            iVar6 = FUN_00474798(param_2,iVar9);
            uVar4 = *(undefined4 *)(iVar6 + 0x44);
            uVar10 = 0;
            iVar6 = FUN_00474798(param_2,iVar9);
            uVar8 = *(undefined4 *)(iVar6 + 0x40);
            uVar7 = FUN_00474798(param_2,iVar9);
            FUN_00517f10(local_8,uVar7,uVar8,uVar10,uVar4);
            RestoreDC(pHVar2,local_c);
            iVar9 = iVar9 + 1;
            local_10 = local_10 + -1;
          } while (local_10 != 0);
        }
      }
      cVar1 = FUN_00404544(param_2,PTR_LAB_00488b60);
      if ((cVar1 != '\0') && (param_2[0x5b] != 0)) {
        FUN_00458aec(pHVar2,param_2[0x5b],param_2[0x5b]);
      }
      cVar1 = FUN_0051ca70(param_2,7);
      if (cVar1 == '\0') {
        FUN_0045eb20(param_2,pHVar2,0,0);
      }
      else {
        uVar4 = FUN_00460b1c(param_2);
        FUN_0051c9dc(uVar4,0x26,pHVar2);
        lParam = 0;
        Msg = 0x317;
        pHVar3 = pHVar2;
        pHVar5 = (HWND)FUN_00460b1c(param_2);
        SendMessageA(pHVar5,Msg,(WPARAM)pHVar3,lParam);
        uVar4 = FUN_00460b1c(param_2);
        FUN_0051c9dc(uVar4,0x26,0);
      }
      FUN_00517dec(param_2,local_8);
      if ((param_4 != 0) && (*(int *)(param_4 + 0x280) != 0)) {
        (**(code **)(*param_2 + 0x44))(param_2,&local_20);
        uVar4 = FUN_00539e28(param_4);
        uVar8 = FUN_00539d90(param_4);
        FUN_00407c24(&local_20,uVar8,uVar4);
        iVar6 = (**(code **)(*local_8 + 0x20))();
        if (iVar6 <= local_20.bottom) {
          local_20.bottom = (**(code **)(*local_8 + 0x20))();
          local_20.bottom = local_20.bottom + -1;
        }
        FUN_00523bc4(local_8,&local_20,0xff,0x1fffffff);
      }
      cVar1 = FUN_00404544(param_2,PTR_LAB_00488b60);
      if ((cVar1 != '\0') && (param_2[0x5b] != 0)) {
        FUN_00458aec(pHVar2,-param_2[0x5b],-param_2[0x5b]);
      }
    }
  }
  return;
}

