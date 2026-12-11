// rea decompile_all
// name: FUN_0045e4f8
// address: 0x45e4f8
// body: available
// range: 0x45e4f8-0x45e65a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e4f8(int param_1,UINT *param_2)

{
  char cVar1;
  byte bVar2;
  int *piVar3;
  int iVar4;
  HWND pHVar5;
  HWND pHVar6;
  UINT Msg;
  UINT wParam;
  undefined4 uVar7;
  UINT UVar8;
  undefined1 local_1c [8];
  undefined1 local_14 [8];
  
  UVar8 = *param_2;
  if ((int)UVar8 < 0x85) {
    if (UVar8 == 0x84) {
      FUN_0045b454(param_1,param_2);
      if (param_2[3] != 0xffffffff) {
        return;
      }
      uVar7 = 0;
      FUN_00408b9c(param_2[2],local_14);
      FUN_00459cf4(param_1,local_14,local_1c,uVar7);
      iVar4 = FUN_0045e3d0(param_1,local_1c,0,uVar7);
      if (iVar4 == 0) {
        return;
      }
      param_2[3] = 1;
      return;
    }
    if (UVar8 == 7) {
      piVar3 = (int *)FUN_00471a10(param_1);
      if ((piVar3 != (int *)0x0) &&
         (cVar1 = (**(code **)(*piVar3 + 0xe8))(piVar3,param_1), cVar1 == '\0')) {
        return;
      }
      goto LAB_0045e64b;
    }
    if (UVar8 != 8) {
      if (UVar8 == 0x1f) {
        pHVar5 = (HWND)FUN_00460b1c(param_1);
        pHVar6 = GetCapture();
        if (((pHVar5 == pHVar6) && (DAT_00776e00 != 0)) &&
           (param_1 == *(int *)(DAT_00776e00 + 0x30))) {
          FUN_0045b388(DAT_00776e00,0x1f,0,0);
        }
      }
      goto LAB_0045e64b;
    }
    bVar2 = *(byte *)(param_1 + 0x54) & 0x20;
  }
  else {
    if (8 < UVar8 - 0x100) {
      if ((UVar8 - 0x200 < 0xb) && (cVar1 = FUN_0045e464(param_1,param_2), cVar1 != '\0')) {
        if (param_2[3] != 0) {
          return;
        }
        cVar1 = FUN_00460e20(param_1);
        if (cVar1 == '\0') {
          return;
        }
        UVar8 = param_2[2];
        wParam = param_2[1];
        Msg = *param_2;
        pHVar5 = (HWND)FUN_00460b1c(param_1);
        DefWindowProcA(pHVar5,Msg,wParam,UVar8);
        return;
      }
      goto LAB_0045e64b;
    }
    bVar2 = FUN_0045a938(param_1);
  }
  if (bVar2 != 0) {
    return;
  }
LAB_0045e64b:
  FUN_0045b454(param_1,param_2);
  return;
}

