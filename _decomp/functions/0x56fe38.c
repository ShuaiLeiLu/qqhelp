// rea decompile_all
// name: FUN_0056fe38
// address: 0x56fe38
// body: available
// range: 0x56fe38-0x570073 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56fe91 (push 0x570074 followed by fs-segment stack chaining); handler 0x570074 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056fe38(HWND param_1,int param_2,int *param_3,int param_4,int param_5,char param_6,
                 HDC param_7,int *param_8)

{
  HWND hWnd;
  BOOL BVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  HDC hdcSrc;
  int cy;
  int cx;
  undefined4 *in_FS_OFFSET;
  LONG LVar5;
  LONG LVar6;
  int x1;
  LONG bottom;
  DWORD rop;
  undefined4 uVar7;
  tagRECT local_30;
  tagRECT local_20;
  int local_10;
  int *local_c;
  int local_8;
  
  local_c = param_3;
  local_8 = param_2;
  if (param_6 != '\0') {
    FUN_00527f4c(param_2,0,DAT_00570084);
  }
  local_10 = SaveDC(param_7);
  IntersectClipRect(param_7,*param_8,param_8[1],param_8[2],param_8[3]);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)register0x00000010 + -0x48;
  hWnd = GetTopWindow(param_1);
  GetWindowRect(param_1,&local_20);
  for (; hWnd != (HWND)0x0; hWnd = GetWindow(hWnd,2)) {
    BVar1 = IsWindowVisible(hWnd);
    if (BVar1 != 0) {
      GetWindowRect(hWnd,&local_30);
      FUN_00407c24(&local_30,-param_5 - local_20.left,-param_4 - local_20.top);
      uVar2 = GetWindowLongA(hWnd,-0x10);
      if (((uVar2 & 7) == 7) && (uVar2 = GetWindowLongA(hWnd,-0x14), (uVar2 & 0x200) != 0x200)) {
        if (*(int *)PTR_DAT_00786e3c != 0) {
          uVar3 = FUN_00566eac(*(undefined4 *)PTR_DAT_00786e3c,s_GROUPBOX_00570090);
          uVar3 = FUN_00566f04(*(undefined4 *)PTR_DAT_00786e3c,uVar3,s_GROUPBOX_00570090,
                               s_BORDERSMASK_005700a4);
          iVar4 = FUN_0051c9dc(hWnd,0x1b,0);
          ExcludeClipRect(param_7,local_30.left,local_30.top,local_30.right,iVar4 + local_30.top);
          LVar5 = local_30.bottom;
          iVar4 = FUN_005680d4(*(undefined4 *)PTR_DAT_00786e3c,uVar3);
          ExcludeClipRect(param_7,local_30.left,local_30.top,iVar4 + local_30.left,LVar5);
          LVar5 = local_30.top;
          LVar6 = local_30.right;
          bottom = local_30.bottom;
          iVar4 = FUN_00568140(*(undefined4 *)PTR_DAT_00786e3c,uVar3);
          ExcludeClipRect(param_7,local_30.right - iVar4,LVar5,LVar6,bottom);
          LVar5 = local_30.right;
          LVar6 = local_30.bottom;
          iVar4 = FUN_00568084(*(undefined4 *)PTR_DAT_00786e3c,uVar3);
          ExcludeClipRect(param_7,local_30.left,local_30.bottom - iVar4,LVar5,LVar6);
        }
      }
      else {
        ExcludeClipRect(param_7,local_30.left,local_30.top,local_30.right,local_30.bottom);
      }
    }
  }
  rop = 0xcc0020;
  iVar4 = local_c[1];
  x1 = *local_c;
  FUN_0043b8dc(*(undefined4 *)(local_8 + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  cy = FUN_0055aa68(param_8,0);
  cx = FUN_0055aa54(param_8,0);
  BitBlt(param_7,*param_8,param_8[1],cx,cy,hdcSrc,x1,iVar4,rop);
  *in_FS_OFFSET = uVar7;
  RestoreDC(param_7,local_10);
  return;
}

