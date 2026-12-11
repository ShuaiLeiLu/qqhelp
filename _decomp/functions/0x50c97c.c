// rea decompile_all
// name: FUN_0050c97c
// address: 0x50c97c
// body: available
// range: 0x50c97c-0x50caf7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0050c97c(int *param_1,int param_2,undefined1 param_3)

{
  char cVar1;
  char cVar2;
  WPARAM wParam;
  HWND hWnd;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 uVar5;
  undefined2 extraout_var_02;
  byte bVar6;
  int aiStackY_17f8 [1520];
  UINT Msg;
  int *piVar7;
  undefined4 uVar8;
  tagPOINT local_24;
  int local_1c;
  int aiStack_18 [3];
  
  bVar6 = 0;
  *param_1 = 0;
  *(undefined1 *)(param_1 + 0xc) = 0;
  *(undefined1 *)((int)param_1 + 0x31) = param_3;
  FUN_00407b64(0,0,0,&local_1c,0);
  piVar7 = param_1 + (uint)bVar6 * -2 + 9;
  param_1[8] = local_1c;
  *piVar7 = aiStack_18[(uint)bVar6 * -2];
  piVar7[(uint)bVar6 * -2 + 1] = aiStack_18[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  (piVar7 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1] =
       (aiStack_18 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
  cVar1 = *(char *)((int)param_1 + 0x31);
  cVar2 = FUN_00404544(param_2,PTR_LAB_00455f20);
  uVar5 = extraout_var;
  if (cVar2 != '\0') {
    cVar2 = FUN_00460e20(param_2);
    uVar5 = extraout_var_00;
    if (cVar2 != '\0') {
      piVar7 = param_1;
      wParam = FUN_00408bc8(0,CONCAT22(extraout_var_00,0x22));
      Msg = 0xa100;
      hWnd = (HWND)FUN_00460b1c(param_2);
      SendMessageA(hWnd,Msg,wParam,(LPARAM)piVar7);
      uVar5 = extraout_var_01;
      goto LAB_0050ca0c;
    }
  }
  piVar7 = param_1;
  uVar4 = FUN_00408bc8(0,CONCAT22(uVar5,0x22));
  FUN_0045b388(param_2,0xa100,uVar4,piVar7);
  uVar5 = extraout_var_02;
LAB_0050ca0c:
  if ((char)param_1[0xc] == '\0') {
    if (cVar1 == '\0') {
      *(undefined1 *)(param_1 + 0xc) = 1;
      uVar8 = 0;
      uVar4 = FUN_00408bc8(0,CONCAT22(uVar5,0x15));
      iVar3 = FUN_0045b388(param_2,0xa100,uVar4,uVar8);
      param_1[1] = iVar3;
      if (iVar3 == 0) {
        iVar3 = FUN_004358a0(*(undefined4 *)(param_2 + 0x70));
        param_1[1] = iVar3;
      }
      if ((*(char *)((int)param_1 + 0x31) != '\0') && (*param_1 != 0)) {
        FUN_00510860(param_1[0xd],param_1 + 4,param_1[1]);
      }
    }
    else {
      iVar3 = SaveDC((HDC)param_1[0xd]);
      GetViewportOrgEx((HDC)param_1[0xd],&local_24);
      SetViewportOrgEx((HDC)param_1[0xd],local_24.x - param_1[2],local_24.y - param_1[3],
                       (LPPOINT)0x0);
      FUN_00407c24(param_1 + 4,param_1[2],param_1[3]);
      IntersectClipRect((HDC)param_1[0xd],param_1[4],param_1[5],param_1[6],param_1[7]);
      FUN_0045b388(param_2,0x14,param_1[0xd],0);
      FUN_0045b388(param_2,0xf,param_1[0xd],0);
      RestoreDC((HDC)param_1[0xd],iVar3);
    }
  }
  return 1;
}

