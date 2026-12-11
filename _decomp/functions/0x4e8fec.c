// rea decompile_all
// name: FUN_004e8fec
// address: 0x4e8fec
// body: available
// range: 0x4e8fec-0x4e92a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e8fec(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  bool bVar12;
  undefined4 uVar13;
  tagRECT *ptVar14;
  tagRECT local_30;
  undefined1 local_20 [16];
  
  if (*(int *)(param_1 + 8) != 0) {
    FUN_004e92a8(param_1,local_20);
    iVar1 = FUN_0055aa54(local_20,0);
    iVar1 = *(int *)(param_1 + 0x1c) - (iVar1 + 2);
    uVar2 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x10);
    bVar12 = (uVar2 & 0x2000) == 0x2000;
    uVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0xf2,0,0);
    FUN_00407b64(0,0,iVar1,&local_30,0);
    if (bVar12) {
      uVar10 = 0x410;
    }
    else {
      uVar10 = 0x420;
    }
    FUN_004d5f98(param_1);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar3 = FUN_00436ed0();
    FUN_00510dcc(uVar3,*(undefined4 *)(param_1 + 8),&local_30,uVar10);
    iVar4 = FUN_0055aa68(&local_30,0);
    iVar5 = FUN_0055aa54(&local_30,0);
    uVar6 = *(int *)(param_1 + 0x20) - iVar4;
    iVar4 = (int)uVar6 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
    }
    iVar4 = FUN_0043db50(iVar4,0);
    iVar7 = *(int *)(param_1 + 0x20) - iVar4;
    uVar11 = 0;
    uVar6 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x10);
    if ((uVar6 & 0x20) == 0x20) {
      uVar6 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
      if ((uVar6 & 0x2000) == 0x2000) {
        FUN_004e92a8(param_1,local_20);
        iVar1 = FUN_0055aa54(local_20,0);
        local_30.right = (*(int *)(param_1 + 0x1c) - iVar1) + -6;
        local_30.left = local_30.right - iVar5;
        if (!bVar12) {
          uVar11 = 2;
        }
        uVar11 = uVar11 | 0x20000;
        local_30.top = iVar4;
        local_30.bottom = iVar7;
      }
      else {
        FUN_00407b64(2,iVar4,iVar5 + 2,&local_30,iVar7);
      }
    }
    else {
      FUN_00407b64((*(int *)(param_1 + 0x1c) - iVar1) + 2,iVar4,
                   (*(int *)(param_1 + 0x1c) - iVar1) + 2 + iVar5,&local_30,iVar7);
      uVar11 = 0;
      FUN_00407c24(&local_30,-(uint)bVar12,0xffffffff);
    }
    if (bVar12) {
      uVar11 = uVar11 | 0x10;
    }
    else {
      uVar11 = uVar11 | 0x20;
    }
    ptVar14 = &local_30;
    uVar10 = *(undefined4 *)(param_1 + 0x6c);
    uVar3 = FUN_0056d5dc(uVar10);
    uVar13 = 0;
    uVar8 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar9 = FUN_0040579c(*(undefined4 *)(param_1 + 8));
    FUN_00511c04(uVar8,uVar9,1,uVar13,uVar3,uVar10,uVar11,ptVar14);
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00436328(*(undefined4 *)(iVar1 + 0x10),5);
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar1 + 0x14),0);
    if ((uVar2 & 8) == 8) {
      InflateRect(&local_30,2,0);
      iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar1 = FUN_0043da8c(1,*(undefined4 *)
                              (*(int *)(iVar1 + 0x7894) + 8 +
                              *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300));
      uVar8 = 0x1fffffff;
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      uVar10 = *(undefined4 *)
                (*(int *)(iVar4 + 0x7894) + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0x10 +
                iVar1 * 0x38);
      uVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      FUN_00517188(uVar3,&local_30,uVar10,uVar8);
    }
  }
  return;
}

