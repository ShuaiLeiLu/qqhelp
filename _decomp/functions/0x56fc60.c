// rea decompile_all
// name: FUN_0056fc60
// address: 0x56fc60
// body: available
// range: 0x56fc60-0x56fe22 inclusive
// range: 0x56fe2a-0x56fe32 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56fcd7 (push 0x56fe23 followed by fs-segment stack chaining); handler 0x56fe23 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056fc60(undefined4 param_1,int param_2,int *param_3,int param_4,int param_5,char param_6,
                 HDC param_7,int *param_8)

{
  char cVar1;
  int nSavedDC;
  int iVar2;
  undefined4 uVar3;
  HDC hdcSrc;
  int cy;
  int cx;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  DWORD rop;
  undefined4 uVar5;
  undefined4 local_18;
  
  if (*(int **)(param_2 + 0x4c) != (int *)0x0) {
    cVar1 = (**(code **)(**(int **)(param_2 + 0x4c) + 0x1c))();
    if (cVar1 == '\0') {
      if (param_6 != '\0') {
        FUN_00527f4c(param_2,0,DAT_0056fe34);
      }
      nSavedDC = SaveDC(param_7);
      IntersectClipRect(param_7,*param_8,param_8[1],param_8[2],param_8[3]);
      uVar5 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)register0x00000010 + -0x30;
      local_18 = FUN_0045d814(param_1);
      if (-1 < local_18 + -1) {
        iVar4 = 0;
        do {
          iVar2 = FUN_0045d7d8(param_1,iVar4);
          uVar3 = FUN_0045d7d8(param_1,iVar4);
          cVar1 = FUN_00404544(uVar3,PTR_PTR_004562fc);
          if ((cVar1 == '\0') || (*PTR_PTR_00786490 == '\0')) {
            uVar3 = FUN_0045d7d8(param_1,iVar4);
            cVar1 = FUN_00404544(uVar3,DAT_007750d8);
            if (((cVar1 == '\0') &&
                (((*(char *)(iVar2 + 0x57) != '\0' && (*(int *)(iVar2 + 0x40) < param_8[2])) &&
                 (*(int *)(iVar2 + 0x44) < param_8[3])))) &&
               ((*param_8 < *(int *)(iVar2 + 0x40) + *(int *)(iVar2 + 0x48) &&
                (param_8[1] < *(int *)(iVar2 + 0x44) + *(int *)(iVar2 + 0x4c))))) {
              if (((*(byte *)(iVar2 + 0x1c) & 0x10) == 0) && ((*(byte *)(iVar2 + 0x50) & 0x40) == 0)
                 ) {
                uVar3 = FUN_0045d7d8(param_1,iVar4);
                cVar1 = FUN_00404544(uVar3,PTR_PTR_004562fc);
                if (cVar1 == '\0') goto LAB_0056fdb7;
              }
              ExcludeClipRect(param_7,*(int *)(iVar2 + 0x40) + param_5,
                              *(int *)(iVar2 + 0x44) + param_4,
                              *(int *)(iVar2 + 0x40) + *(int *)(iVar2 + 0x48) + param_5,
                              *(int *)(iVar2 + 0x44) + *(int *)(iVar2 + 0x4c) + param_4);
            }
          }
LAB_0056fdb7:
          iVar4 = iVar4 + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
      rop = 0xcc0020;
      iVar4 = param_3[1];
      iVar2 = *param_3;
      FUN_0043b8dc(*(undefined4 *)(param_2 + 0x4c));
      hdcSrc = (HDC)FUN_00436ed0();
      cy = FUN_0055aa68(param_8,0);
      cx = FUN_0055aa54(param_8,0);
      BitBlt(param_7,*param_8,param_8[1],cx,cy,hdcSrc,iVar2,iVar4,rop);
      *in_FS_OFFSET = uVar5;
      RestoreDC(param_7,nSavedDC);
      return;
    }
  }
  return;
}

