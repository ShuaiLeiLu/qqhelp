// rea decompile_all
// name: FUN_00545878
// address: 0x545878
// body: available
// range: 0x545878-0x545bf1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00545878(int param_1,int param_2)

{
  int *piVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  HDC hdcSrc;
  undefined1 *puVar11;
  tagRECT *lpRect;
  DWORD rop;
  tagRECT tStack_40;
  undefined1 local_30 [8];
  undefined1 local_28 [8];
  undefined1 local_20 [16];
  
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar4 = IsWindowVisible(pHVar3);
  if ((BVar4 == 0) || (*(char *)(param_1 + 0x96) == '\0')) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    return;
  }
  if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x56) & 0x800) == 0x800) {
    return;
  }
  if (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0') {
    return;
  }
  if (((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x80) == 0) &&
     (*(int *)(param_2 + 4) != *(int *)(param_2 + 8))) {
    cVar2 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
    if ((cVar2 == '\0') ||
       (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02' &&
         (iVar5 = FUN_00474718(*(int *)(param_1 + 0x264)), iVar5 != 0)) &&
        (iVar5 = FUN_00474718(*(undefined4 *)(param_1 + 0x264)), *(char *)(iVar5 + 0x22b) == '\x02')
        ))) {
      lpRect = &tStack_40;
      if (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') &&
          (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0)) && (*(int *)PTR_DAT_007872e8 != 0)) {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
        GetClientRect(pHVar3,lpRect);
        FUN_00459b50(*(undefined4 *)(param_1 + 0x264),local_30);
        cVar2 = FUN_00407b88(&tStack_40,local_30);
        if (cVar2 != '\0') {
          FUN_00459b50(*(undefined4 *)(param_1 + 0x264),local_30);
          cVar2 = FUN_00407b88(&tStack_40,local_28);
          if (cVar2 != '\0') {
            uVar6 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            iVar5 = FUN_00530854(uVar6,*(undefined4 *)(param_1 + 0x280),1);
            iVar7 = FUN_00532494(param_1,1);
            iVar8 = FUN_00539f1c(param_1);
            iVar9 = FUN_0053a60c(param_1);
            iVar5 = iVar5 + iVar7 + iVar8 * iVar9 + 1;
            piVar1 = *(int **)(*(int *)(param_1 + 0xc0) + 0x4c);
            uVar6 = (**(code **)(*piVar1 + 0x20))();
            uVar6 = FUN_0043da8c(uVar6,iVar5);
            (**(code **)(*piVar1 + 0x34))(piVar1,uVar6);
            *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          }
        }
      }
      FUN_0053bd90(param_1,*(undefined4 *)(param_2 + 4));
      if (((char)PTR_LAB_00408cff_1_0077aed4 != '\0') &&
         (PTR_LAB_00408cff_1_0077aed4._0_1_ = '\0',
         *(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')) {
        DAT_0077aed8 = param_1;
      }
    }
    else if (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) == '\0') {
      iVar5 = *(int *)(param_1 + 0xc0);
      if ((*(int *)(iVar5 + 0x4c) != 0) && (*(char *)(iVar5 + 0x80) == '\0')) {
        uVar6 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
        puVar11 = local_30;
        uVar10 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
        FUN_00407b64(0,0,uVar10,puVar11,uVar6);
        iVar7 = FUN_00539e28(param_1);
        iVar8 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
        iVar7 = iVar7 + iVar8;
        puVar11 = local_20;
        iVar8 = FUN_00539d90(param_1);
        iVar9 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
        iVar8 = iVar8 + iVar9;
        uVar6 = FUN_00539e28(param_1);
        uVar10 = FUN_00539d90(param_1);
        FUN_00407b64(uVar10,uVar6,iVar8,puVar11,iVar7);
        FUN_0056fc60(*(undefined4 *)(param_1 + 0x264),iVar5,local_20);
      }
      FUN_0051bf58(*(undefined4 *)(param_1 + 0x264));
    }
  }
  else if ((*(int *)(param_2 + 4) != 0) && (*(char *)(*(int *)(param_1 + 0xc0) + 0x80) == '\0')) {
    cVar2 = FUN_0056b7b0(*(int *)(param_1 + 0xc0));
    if (cVar2 == '\0') {
      uVar6 = FUN_0056c41c(*(undefined4 *)(param_1 + 0xc0),0,0);
      FUN_00407b64(0,0,*(undefined4 *)(*(int *)(param_1 + 0x264) + 0x48),local_30,
                   *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x4c));
      FUN_00510860(*(undefined4 *)(param_2 + 4),local_30,uVar6);
    }
    else {
      rop = 0xcc0020;
      iVar5 = FUN_00539e28(param_1);
      iVar7 = FUN_00539d90(param_1);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
      hdcSrc = (HDC)FUN_00436ed0();
      BitBlt(*(HDC *)(param_2 + 4),0,0,*(int *)(*(int *)(param_1 + 0x264) + 0x48),
             *(int *)(*(int *)(param_1 + 0x264) + 0x4c),hdcSrc,iVar7,iVar5,rop);
    }
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

