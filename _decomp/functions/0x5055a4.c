// rea decompile_all
// name: FUN_005055a4
// address: 0x5055a4
// body: available
// range: 0x5055a4-0x50578c inclusive
// range: 0x505794-0x50579c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x505628 (push 0x50578d followed by fs-segment stack chaining); handler 0x50578d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005055a4(int param_1,int param_2,int param_3,HDC param_4)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  tagRECT *ptVar6;
  HDC pHVar7;
  undefined1 auStack_32 [2];
  tagRECT local_20;
  int local_10;
  HDC local_c;
  int local_8;
  
  if (-1 < param_2) {
    local_8 = param_1;
    iVar2 = FUN_00490fbc(param_1);
    if ((param_2 < iVar2) && (*(char *)(*(int *)(local_8 + 0x288) + 0x28) == '\0')) {
      if ((*(char *)(local_8 + 0x20c) == '\0') && (param_3 == 1)) {
        param_3 = 0;
      }
      if (param_4 == (HDC)0x0) {
        pHVar3 = (HWND)FUN_00460b1c(local_8);
        local_c = GetDC(pHVar3);
      }
      else {
        local_c = param_4;
      }
      local_10 = SaveDC(local_c);
      *in_FS_OFFSET = auStack_32 + -6;
      FUN_00490fa4(local_8,param_2);
      uVar4 = FUN_00490638();
      FUN_00490484(local_8,uVar4,&local_20);
      iVar2 = FUN_00505448(local_8);
      if (iVar2 != 0) {
        iVar2 = FUN_00505448(local_8);
        if (*(char *)(iVar2 + 0x230) == '\x02') {
          iVar2 = FUN_00490fa4(local_8,param_2);
          iVar5 = FUN_00505448(local_8);
          if (iVar2 != iVar5) {
            IntersectClipRect(local_c,local_20.left,local_20.top,local_20.right,local_20.bottom);
            cVar1 = FUN_0056e41c(*(undefined4 *)(local_8 + 0x288),0);
            if (cVar1 == '\0') {
              FUN_00505448(local_8);
              uVar4 = FUN_00490638();
              FUN_00490484(local_8,uVar4,&local_20);
              InflateRect(&local_20,2,2);
            }
            else {
              ptVar6 = &local_20;
              FUN_00505448(local_8);
              uVar4 = FUN_00490638();
              FUN_00505984(local_8,uVar4,1,ptVar6);
            }
            ExcludeClipRect(local_c,local_20.left,local_20.top,local_20.right,local_20.bottom);
          }
        }
      }
      if (param_2 == *(int *)(local_8 + 0x2e8)) {
        param_3 = 2;
      }
      cVar1 = FUN_0056e41c(*(undefined4 *)(local_8 + 0x288),0);
      pHVar7 = local_c;
      if (cVar1 == '\0') {
        FUN_005086bc(local_8,param_2,param_3);
      }
      else {
        FUN_005049cc(local_8,param_2,param_3);
      }
      *in_FS_OFFSET = pHVar7;
      RestoreDC(local_c,local_10);
      if (param_4 == (HDC)0x0) {
        pHVar7 = local_c;
        pHVar3 = (HWND)FUN_00460b1c(local_8);
        ReleaseDC(pHVar3,pHVar7);
      }
      return;
    }
  }
  return;
}

