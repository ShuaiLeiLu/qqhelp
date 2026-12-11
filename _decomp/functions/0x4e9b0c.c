// rea decompile_all
// name: FUN_004e9b0c
// address: 0x4e9b0c
// body: available
// range: 0x4e9b0c-0x4e9c87 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004e9b0c(int param_1)

{
  undefined4 uVar1;
  char cVar2;
  HICON hIcon;
  HDC pHVar3;
  undefined4 uVar4;
  LRESULT LVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  HDC hdc;
  int iVar8;
  undefined1 *puVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  undefined4 uVar13;
  int iVar14;
  undefined4 uVar15;
  UINT istepIfAniCur;
  undefined4 uVar16;
  int x1;
  HBRUSH hbrFlickerFreeDraw;
  undefined1 *puVar17;
  int y1;
  UINT diFlags;
  DWORD rop;
  undefined1 auStack_4c [36];
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [16];
  
  if (*(char *)(param_1 + 0x78) == '\0') {
    hIcon = (HICON)SendMessageA(*(HWND *)(param_1 + 0x54),0x171,0,0);
    if (hIcon == (HICON)0x0) {
      uVar4 = 0;
    }
    else {
      diFlags = 3;
      hbrFlickerFreeDraw = (HBRUSH)0x0;
      istepIfAniCur = 0;
      iVar14 = 0;
      iVar12 = 0;
      iVar10 = 0;
      iVar8 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar3 = (HDC)FUN_00436ed0();
      DrawIconEx(pHVar3,iVar8,iVar10,hIcon,iVar12,iVar14,istepIfAniCur,hbrFlickerFreeDraw,diFlags);
      uVar4 = 1;
    }
  }
  else {
    if (*(int *)(param_1 + 0x7c) == 0) {
      uVar4 = FUN_0043b30c(PTR_LAB_00434d90,1);
      *(undefined4 *)(param_1 + 0x7c) = uVar4;
      LVar5 = SendMessageA(*(HWND *)(param_1 + 0x54),0x173,0,0);
      FUN_0043c548(uVar4,LVar5);
    }
    puVar17 = auStack_4c;
    cVar2 = (**(code **)(**(int **)(param_1 + 0x7c) + 0x1c))();
    if (cVar2 == '\0') {
      cVar2 = FUN_0043b9c8(*(undefined4 *)(param_1 + 0x7c));
      if (cVar2 == '\a') {
        uVar4 = *(undefined4 *)(param_1 + 0x7c);
        uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
        FUN_0055af0c(uVar1,0,0,auStack_4c);
        uVar16 = 1;
        uVar15 = 0x1fffffff;
        uVar13 = 1;
        uVar11 = 1;
        uVar6 = (**(code **)(**(int **)(param_1 + 0x7c) + 0x20))();
        puVar9 = auStack_28;
        uVar7 = (**(code **)(**(int **)(param_1 + 0x7c) + 0x2c))();
        FUN_00407b64(0,0,uVar7,puVar9,uVar6);
        puVar9 = auStack_28;
        FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),auStack_18,*(undefined4 *)(param_1 + 0x20))
        ;
        FUN_005135c4(auStack_18,puVar9,uVar1,uVar11,uVar13,uVar15,uVar16,puVar17,uVar4);
      }
      else {
        rop = 0xcc0020;
        y1 = 0;
        x1 = 0;
        FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7c));
        pHVar3 = (HDC)FUN_00436ed0();
        uVar4 = (**(code **)(**(int **)(param_1 + 0x7c) + 0x20))();
        iVar8 = FUN_0043da8c(*(undefined4 *)(param_1 + 0x20),uVar4);
        uVar4 = (**(code **)(**(int **)(param_1 + 0x7c) + 0x2c))();
        iVar10 = FUN_0043da8c(*(undefined4 *)(param_1 + 0x1c),uVar4);
        iVar14 = 0;
        iVar12 = 0;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
        hdc = (HDC)FUN_00436ed0();
        BitBlt(hdc,iVar12,iVar14,iVar10,iVar8,pHVar3,x1,y1,rop);
      }
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}

