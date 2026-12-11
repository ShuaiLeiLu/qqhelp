// rea decompile_all
// name: FUN_0055324c
// address: 0x55324c
// body: available
// range: 0x55324c-0x553412 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0055324c(int *param_1,int param_2)

{
  ushort uVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  HWND pHVar6;
  int iVar7;
  UINT UVar8;
  WPARAM WVar9;
  LPARAM LVar10;
  
  uVar1 = *(ushort *)(param_2 + 6);
  if (uVar1 < 4) {
    if (uVar1 == 3) {
      iVar4 = FUN_0056d940(param_1[0xa7]);
      if (iVar4 != *(int *)(param_2 + 8)) {
        return 1;
      }
      iVar4 = (**(code **)(*param_1 + 0xcc))();
      LVar10 = 0;
      WVar9 = 0;
      UVar8 = 0x14f;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar6,UVar8,WVar9,LVar10);
      iVar7 = (**(code **)(*param_1 + 0xcc))();
      if (iVar4 != iVar7) {
        (**(code **)(*param_1 + 0xd0))(param_1,iVar4);
      }
      FUN_0056ef4c(param_2,param_1[0xa7]);
      (**(code **)(*param_1 + 0x80))();
      return 1;
    }
    if (uVar1 == 1) {
      iVar4 = FUN_0056d940(param_1[0xa7]);
      if (iVar4 != *(int *)(param_2 + 8)) {
        return 1;
      }
      FUN_0056ef4c(param_2,param_1[0xa7]);
      piVar2 = (int *)param_1[0xad];
      if (piVar2 == (int *)0x0) {
        return 1;
      }
      (**(code **)(*piVar2 + 0x18))(piVar2,param_2);
      return 1;
    }
    if (uVar1 == 2) {
      iVar4 = FUN_0056d940(param_1[0xa7]);
      if (iVar4 != *(int *)(param_2 + 8)) {
        return 1;
      }
      FUN_0056ef4c(param_2,param_1[0xa7]);
      if (*(char *)(param_1[0xa7] + 0xd) == '\0') {
        FUN_0045a350(param_1,0xff000005);
      }
      if (*(char *)(param_1[0xa7] + 0xc) == '\0') {
        FUN_00435d60(param_1[0x1a],0xff000008);
      }
      pHVar6 = (HWND)param_1[0xaa];
      if (pHVar6 == (HWND)0x0) {
        return 1;
      }
      uVar5 = GetWindowLongA(pHVar6,-0x10);
      SetWindowLongA(pHVar6,-0x10,uVar5 & 0xfffbffff | 0x800000);
      FUN_004d753c(param_1[0xaa],1,0,param_1 + 0xad);
      param_1[0xaa] = 0;
      return 1;
    }
  }
  else {
    if (uVar1 == 6) {
      cVar3 = FUN_0056d954(param_1[0xa7]);
      if (cVar3 == '\0') {
        return 1;
      }
      *(undefined1 *)(param_1[0xa7] + 0x28) = 0;
      (**(code **)(*param_1 + 0x80))();
      return 1;
    }
    if (uVar1 == 0x1e) {
      LVar10 = 0;
      WVar9 = 0;
      UVar8 = 0xb014;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar6,UVar8,WVar9,LVar10);
      return 1;
    }
  }
  FUN_0056e4c0(param_2,param_1[0xa7]);
  return 1;
}

