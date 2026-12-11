// rea decompile_all
// name: FUN_004e70a4
// address: 0x4e70a4
// body: available
// range: 0x4e70a4-0x4e7320 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e711d (push 0x4e7321 followed by fs-segment stack chaining); handler 0x4e7321 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e70a4(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  WPARAM wParam;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  HDC hdcSrc;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 auStackY_1874 [1501];
  undefined1 *puVar9;
  undefined4 uVar10;
  DWORD rop;
  undefined4 uVar11;
  LONG *pLVar12;
  undefined1 local_c4 [2];
  undefined1 auStack_c2 [6];
  undefined1 local_bc [36];
  undefined4 local_98;
  undefined4 auStack_94 [3];
  undefined1 local_88 [8];
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 auStack_74 [7];
  undefined1 local_57;
  undefined4 local_54;
  tagPAINTSTRUCT local_50;
  undefined4 local_10;
  HDC local_c;
  LONG local_8;
  
  bVar8 = 0;
  pLVar12 = &(&local_50)[1].rcPaint.top;
  local_8 = param_1;
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc);
  BeginPaint(*(HWND *)(local_8 + 0x54),&local_50);
  local_c = GetDC(*(HWND *)(local_8 + 0x54));
  local_10 = FUN_00515d88(*(undefined4 *)(local_8 + 0x1c),*(undefined4 *)(local_8 + 0x20));
  uVar11 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_c4 + -0x18;
  iVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
  iVar2 = *(int *)(iVar2 + 0x7a5c);
  uVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
  cVar1 = FUN_005606c0(uVar3,iVar2);
  if (cVar1 != '\0') {
    FUN_0043b8dc(local_10);
    local_54 = FUN_00436ed0();
    FUN_00407b64(0,0,*(undefined4 *)(local_8 + 0x1c),&local_98,*(undefined4 *)(local_8 + 0x20));
    local_78 = local_98;
    auStack_74[(uint)bVar8 * -2] = auStack_94[(uint)bVar8 * -2];
    auStack_74[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
         auStack_94[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    (auStack_74 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
         (auStack_94 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
    local_80 = *(undefined4 *)(local_8 + 0x24);
    local_7c = *(undefined4 *)(local_8 + 0x28);
    local_57 = 1;
    puVar9 = local_88;
    wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x22));
    SendMessageA(*(HWND *)(local_8 + 0x3c),0xa100,wParam,(LPARAM)puVar9);
    uVar10 = 1;
    iVar4 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    iVar4 = *(int *)(iVar4 + 0x788c) + iVar2 * 0x38;
    FUN_0055af0c(local_10,0,0,local_bc);
    puVar9 = local_bc;
    iVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    iVar5 = FUN_0055aa68(*(int *)(iVar5 + 0x788c) + 0xc + iVar2 * 0x38,0);
    iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    iVar6 = *(short *)(*(int *)(iVar6 + 0x788c) + 0x1e + iVar2 * 0x38) + 1;
    uVar3 = FUN_0043db50(*(int *)(local_8 + 0x20) - iVar5 / iVar6,0,iVar6,puVar9,iVar4);
    iVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    iVar5 = FUN_0055aa54(*(int *)(iVar5 + 0x788c) + 0xc + iVar2 * 0x38,0);
    iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    uVar7 = FUN_0043db50(*(int *)(local_8 + 0x1c) -
                         iVar5 / (int)*(short *)(*(int *)(iVar6 + 0x788c) + 0x1c + iVar2 * 0x38),0);
    FUN_00407b80(uVar7,uVar3,local_c4);
    FUN_00525ecc(local_10,local_c4,0,puVar9,iVar4,uVar10);
    rop = 0xcc0020;
    iVar4 = 0;
    iVar2 = 0;
    FUN_0043b8dc(local_10);
    hdcSrc = (HDC)FUN_00436ed0();
    BitBlt(local_c,0,0,*(int *)(local_8 + 0x1c),*(int *)(local_8 + 0x20),hdcSrc,iVar2,iVar4,rop);
  }
  *in_FS_OFFSET = uVar11;
  FUN_00414340(&local_10,uVar11,pLVar12);
  ReleaseDC(*(HWND *)(local_8 + 0x54),local_c);
  EndPaint(*(HWND *)(local_8 + 0x54),&local_50);
  return;
}

