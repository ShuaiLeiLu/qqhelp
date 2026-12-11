// rea decompile_all
// name: FUN_004dd0a8
// address: 0x4dd0a8
// body: available
// range: 0x4dd0a8-0x4dd2b8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004dd0a8(int *param_1,undefined4 *param_2)

{
  ushort uVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar1 = *(ushort *)((int)param_2 + 6);
  if (uVar1 < 0x1b) {
    if (uVar1 == 0x1a) {
      *(undefined4 *)param_2[2] = *(undefined4 *)(param_1[0x1b] + 0x34);
      return 1;
    }
    if (uVar1 == 3) {
      iVar3 = FUN_0056d940(param_1[0x1b]);
      if (iVar3 != param_2[2]) {
        return 0;
      }
      FUN_004e2eec(param_1,param_2);
      if (param_1[0x1b] == 0) {
        return 0;
      }
      (**(code **)(*param_1 + 0x10))();
      return 0;
    }
    if (uVar1 == 6) {
      if (*(char *)(param_1[0x1b] + 0x28) == '\0') {
        return 0;
      }
      cVar2 = FUN_0056b834(param_1[0x1b],1);
      if (cVar2 == '\0') {
        RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x585);
        return 0;
      }
      return 0;
    }
    if (uVar1 == 7) {
      param_2[3] = 1;
      return 1;
    }
    if (uVar1 == 0x17) {
      FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3,param_1 + 9,param_1 + 7,param_1 + 0xb);
      FUN_004d6fd8(param_1[0x1b],param_1[0x15],(char)param_1[1]);
      FUN_004d68c0(param_1[0x1b],0,param_1);
      return 1;
    }
  }
  else {
    if (uVar1 == 0x22) {
      if (param_1[0x1b] == 0) {
        return 0;
      }
      uVar5 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
      param_2[3] = uVar5;
      iVar3 = param_2[2];
      if (*(char *)(iVar3 + 0x30) == '\0') {
        if (*(char *)(param_1[0x1b] + 0xd) == '\0') {
          FUN_0056bc84(param_1[0x1b],iVar3,0,0);
        }
        else {
          *(undefined1 *)(iVar3 + 0x30) = 1;
          if (*(int *)(param_1[0x1b] + 0x44) == 0) {
            *(int *)(iVar3 + 4) = param_1[0x2d];
          }
          else {
            *(undefined4 *)(iVar3 + 4) = *(undefined4 *)(*(int *)(param_1[0x1b] + 0x44) + 0x70);
          }
        }
      }
      return 1;
    }
    if (uVar1 == 0x33) {
      uVar4 = GetWindowLongA((HWND)param_1[0x15],-0x14);
      if ((uVar4 & 0x4000) == 0x4000) {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
      }
      else {
        FUN_004e2eec(param_1,param_2);
      }
      return 1;
    }
    if (uVar1 == 0x34) {
      uVar4 = GetWindowLongA((HWND)param_1[0x15],-0x14);
      if ((uVar4 & 0x4000) == 0x4000) {
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        InvalidateRect((HWND)param_1[0x15],(RECT *)0x0,-1);
      }
      else {
        FUN_004e2eec(param_1,param_2);
      }
      return 1;
    }
    if (uVar1 == 0x3c) {
      param_2[3] = *(undefined4 *)PTR_DAT_007870d0;
      return 1;
    }
  }
  uVar5 = FUN_0056e4c0(param_2,param_1[0x1b]);
  return uVar5;
}

