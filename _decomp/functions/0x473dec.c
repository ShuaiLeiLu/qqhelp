// rea decompile_all
// name: FUN_00473dec
// address: 0x473dec
// body: available
// range: 0x473dec-0x474047 inclusive
// range: 0x47406c-0x47414e inclusive
// range: 0x47419a-0x474218 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x473fc7 (push 0x474065 followed by fs-segment stack chaining); handler 0x474065 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x473fe4 (push 0x474048 followed by fs-segment stack chaining); handler 0x474048 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4740c1 (push 0x474193 followed by fs-segment stack chaining); handler 0x474193 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4740de (push 0x47416c followed by fs-segment stack chaining); handler 0x47416c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4740f8 (push 0x47414f followed by fs-segment stack chaining); handler 0x47414f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00473dec(int param_1,int *param_2)

{
  int *piVar1;
  int nSavedDC;
  int iVar2;
  int *piVar3;
  HWND pHVar4;
  HDC hdc;
  undefined4 uVar5;
  int iVar6;
  int *in_FS_OFFSET;
  int *piVar7;
  undefined1 auStack_42 [2];
  undefined1 auStack_36 [2];
  int iStack_30;
  undefined1 *puStack_2c;
  
  iVar6 = *param_2;
  if (iVar6 < 0x47) {
    if (iVar6 == 0x46) {
      if (DAT_00474220 == (*(ushort *)(param_1 + 0x1c) & _DAT_0047421c)) {
        if (((byte)(*(char *)(param_1 + 0x230) - 1U) < 2) && (*(char *)(param_1 + 0x22b) != '\x02'))
        {
          *(uint *)(param_2[2] + 0x18) = *(uint *)(param_2[2] + 0x18) | 2;
        }
        if (((*(char *)(param_1 + 0x230) == '\x01') || (*(char *)(param_1 + 0x230) == '\x03')) &&
           ((*(char *)(param_1 + 0x229) == '\x02' || (*(char *)(param_1 + 0x229) == '\x05')))) {
          *(uint *)(param_2[2] + 0x18) = *(uint *)(param_2[2] + 0x18) | 1;
        }
      }
      goto LAB_00474208;
    }
    if (iVar6 - 6U < 3) {
      if (DAT_00776f8c == '\0') {
        return;
      }
      if ((*param_2 == 7) && ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
        pHVar4 = (HWND)0x0;
        if (*(char *)(param_1 + 0x22f) == '\x02') {
          iVar6 = FUN_00474718(param_1);
          if (iVar6 != 0) {
            FUN_00474718(param_1);
            pHVar4 = (HWND)FUN_00460b1c();
          }
        }
        else if ((*(int *)(param_1 + 0x220) != 0) && (*(int *)(param_1 + 0x220) != param_1)) {
          pHVar4 = (HWND)FUN_00460b1c();
        }
        if (pHVar4 != (HWND)0x0) {
          puStack_2c = (undefined1 *)0x473eaf;
          SetFocus(pHVar4);
          return;
        }
      }
      goto LAB_00474208;
    }
    if (iVar6 == 0x2b) {
      piVar1 = (int *)param_2[2];
      if (((*piVar1 == 1) && (*(int *)(param_1 + 0x248) != 0)) &&
         (iVar6 = FUN_0046dba0(*(undefined4 *)(param_1 + 0x248),piVar1[2],0), iVar6 != 0)) {
        uVar5 = FUN_0043667c(PTR_PTR_00454c6c,1);
        puStack_2c = &LAB_00474065;
        iStack_30 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_30;
        nSavedDC = SaveDC((HDC)piVar1[6]);
        *in_FS_OFFSET = (int)(auStack_42 + 6);
        FUN_00436f50(uVar5,piVar1[6]);
        FUN_00436dcc(uVar5,*(undefined4 *)(DAT_0078af30 + 0x88));
        iVar2 = CONCAT22((short)((uint)piVar1 >> 0x10),(short)piVar1[4]);
        func_0x0046f200(iVar6,uVar5,piVar1 + 7);
        *in_FS_OFFSET = iVar2;
        FUN_00436f50(uVar5,0,&LAB_00474048);
        RestoreDC((HDC)piVar1[6],nSavedDC);
        return;
      }
      goto LAB_00474208;
    }
    if (iVar6 == 0x2c) {
      piVar1 = (int *)param_2[2];
      if (((*piVar1 == 1) && (*(int *)(param_1 + 0x248) != 0)) &&
         (piVar3 = (int *)FUN_0046dba0(*(undefined4 *)(param_1 + 0x248),piVar1[2],0),
         piVar3 != (int *)0x0)) {
        pHVar4 = (HWND)FUN_00460b1c(param_1);
        puStack_2c = (undefined1 *)0x4740b3;
        hdc = GetWindowDC(pHVar4);
        puStack_2c = &LAB_00474193;
        iStack_30 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_30;
        uVar5 = FUN_0043667c(PTR_PTR_00454c6c,1);
        *in_FS_OFFSET = (int)(auStack_42 + 6);
        iVar6 = SaveDC(hdc);
        *in_FS_OFFSET = (int)(auStack_42 + -6);
        FUN_00436f50(uVar5,hdc);
        FUN_00436dcc(uVar5,*(undefined4 *)(DAT_0078af30 + 0x88));
        piVar7 = piVar1 + 4;
        (**(code **)(*piVar3 + 0x38))(piVar3,uVar5,piVar1 + 3);
        *in_FS_OFFSET = (int)piVar7;
        FUN_00436f50(uVar5,0,&LAB_0047414f);
        RestoreDC(hdc,iVar6);
        return;
      }
      goto LAB_00474208;
    }
  }
  else {
    if (iVar6 == 0xb01a) {
      if (*(int *)(param_1 + 0xa0) != 0) {
        FUN_004045b4(param_1);
      }
      goto LAB_00474208;
    }
    if (iVar6 == 0xb01b) {
      if (*(int *)(param_1 + 0xa0) != 0) {
        FUN_004045b4(param_1);
      }
      goto LAB_00474208;
    }
  }
  if (iVar6 == DAT_0078af38) {
    puStack_2c = (undefined1 *)0x4741b3;
    FUN_0045b388(param_1,0xb025,0);
    puStack_2c = (undefined1 *)0x4741c4;
    FUN_0045b388(param_1,0xb024,0);
    puStack_2c = (undefined1 *)0x4741d5;
    FUN_0045b388(param_1,0xb035,0);
    puStack_2c = (undefined1 *)0x4741e6;
    FUN_0045b388(param_1,0xb009,0);
    puStack_2c = (undefined1 *)0x4741f7;
    FUN_0045b388(param_1,0xb008,0);
    puStack_2c = (undefined1 *)0x474208;
    FUN_0045b388(param_1,0xb03d,0);
  }
LAB_00474208:
  FUN_0045e4f8(param_1,param_2);
  return;
}

