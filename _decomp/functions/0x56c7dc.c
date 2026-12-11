// rea decompile_all
// name: FUN_0056c7dc
// address: 0x56c7dc
// body: available
// range: 0x56c7dc-0x56cb2c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056c7dc(int param_1,char param_2,HWND param_3)

{
  int iVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  HWND pHVar6;
  BOOL BVar7;
  HDC pHVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  tagRECT *lpRect;
  undefined *puVar11;
  tagRECT local_3f;
  tagRECT local_2f;
  int local_1c;
  int local_18;
  undefined1 local_14 [8];
  
  iVar4 = FUN_0056d940(param_1);
  if (*(char *)(*(int *)(iVar4 + 0x80) + 4) != '\0') {
    uVar5 = FUN_0056d940(param_1);
    cVar3 = FUN_005606e4(uVar5,*(undefined4 *)(param_1 + 0x34));
    if (cVar3 != '\0') {
      iVar4 = FUN_0056d940(param_1);
      cVar3 = FUN_00569920(*(undefined4 *)(iVar4 + 0xc4),1);
      if (cVar3 == '\0') {
        iVar4 = FUN_0056d940(param_1);
        if (0 < *(int *)(*(int *)(iVar4 + 0x7894) + 0x80 + *(int *)(param_1 + 0x34) * 300)) {
          if (*(int *)(param_1 + 0x44) == 0) {
            if (param_3 != (HWND)0x0) {
              GetWindowRect(param_3,&local_3f);
              pHVar8 = GetWindowDC(param_3);
              GetClipBox(pHVar8,&local_2f);
              ReleaseDC(param_3,pHVar8);
              puVar11 = &DAT_0056cb38;
              iVar4 = FUN_0056d940(param_1);
              uVar5 = *(undefined4 *)
                       (*(int *)(iVar4 + 0x7894) + 0x84 + *(int *)(param_1 + 0x34) * 300);
              uVar10 = 0xff;
              uVar9 = FUN_0051cf08(param_3);
              uVar5 = FUN_004c1cd8(&local_3f,&local_2f,*(undefined4 *)(param_1 + 8),param_1,uVar9,
                                   uVar10,uVar5,puVar11);
              *(undefined4 *)(param_1 + 0x24) = uVar5;
            }
          }
          else if (((*(char *)(param_1 + 0x55) == '\0') ||
                   ((*(byte *)(*(int *)(param_1 + 0x44) + 0x54) & 1) != 0)) ||
                  ((param_2 != '\0' && (*(int *)(param_1 + 0x24) != -1)))) {
            if (*(int *)(param_1 + 0x24) != -1) {
              FUN_004c1df8(param_1 + 0x24);
              *(undefined4 *)(param_1 + 0x24) = 0xffffffff;
            }
          }
          else {
            iVar4 = FUN_00471a10(*(undefined4 *)(param_1 + 0x44));
            if (iVar4 != 0) {
              if (*(int *)(iVar4 + 0x30) == 0) {
                if ((*(char *)(iVar4 + 0x22f) == '\x01') && (*(int *)PTR_DAT_007872e8 != 0)) {
                  uVar5 = FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
                }
                else {
                  uVar5 = FUN_00460b1c();
                }
              }
              else {
                uVar5 = FUN_00460b1c(*(int *)(iVar4 + 0x30));
              }
              if (*(int *)(param_1 + 0x24) == -1) {
                uVar9 = *(undefined4 *)(param_1 + 0x44);
                cVar3 = FUN_00404544(uVar9,PTR_LAB_00455f20);
                if (cVar3 == '\0') {
                  FUN_00407b80(0,0,local_14);
                  FUN_00459cc8(uVar9,local_14,&local_1c);
                  local_3f.left = local_1c;
                  local_3f.top = local_18;
                  FUN_00407b80(*(int *)(*(int *)(param_1 + 0x44) + 0x48) + local_1c,
                               *(int *)(*(int *)(param_1 + 0x44) + 0x4c) + local_18,&local_1c);
                  local_3f.right = local_1c;
                  local_3f.bottom = local_18;
                  pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30));
                  pHVar8 = GetDC(pHVar6);
                  GetClipBox(pHVar8,&local_2f);
                  pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30));
                  ReleaseDC(pHVar6,pHVar8);
                  iVar4 = *(int *)(param_1 + 0x44);
                  iVar1 = *(int *)(iVar4 + 0x40);
                  if (iVar1 < 0) {
                    local_2f.left = -iVar1;
                  }
                  else {
                    local_2f.left = 0;
                  }
                  iVar2 = *(int *)(iVar4 + 0x44);
                  if (iVar2 < 0) {
                    local_2f.top = -iVar2;
                  }
                  else {
                    local_2f.top = 0;
                  }
                  if (local_2f.right < iVar1 + *(int *)(iVar4 + 0x48)) {
                    local_2f.right = local_2f.right - iVar1;
                  }
                  else {
                    local_2f.right = *(int *)(*(int *)(param_1 + 0x44) + 0x48);
                  }
                  iVar4 = *(int *)(iVar4 + 0x4c);
                  if (local_2f.bottom < iVar2 + iVar4) {
                    local_2f.bottom = local_2f.bottom - iVar2;
                  }
                  else {
                    local_2f.bottom = iVar4;
                  }
                  iVar4 = FUN_0056d940(param_1,iVar4,iVar2 + iVar4,&DAT_0056cb38);
                  uVar5 = FUN_004c1cd8(&local_3f,&local_2f,*(undefined4 *)(param_1 + 8),param_1,
                                       uVar5,0xff,
                                       *(undefined4 *)
                                        (*(int *)(iVar4 + 0x7894) + 0x84 +
                                        *(int *)(param_1 + 0x34) * 300));
                  *(undefined4 *)(param_1 + 0x24) = uVar5;
                }
                else {
                  lpRect = &local_3f;
                  pHVar6 = (HWND)FUN_00460b1c(uVar9);
                  BVar7 = GetWindowRect(pHVar6,lpRect);
                  if (BVar7 != 0) {
                    pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
                    pHVar8 = GetWindowDC(pHVar6);
                    iVar4 = GetClipBox(pHVar8,&local_2f);
                    if (iVar4 != 0) {
                      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
                      ReleaseDC(pHVar6,pHVar8);
                      puVar11 = &DAT_0056cb38;
                      iVar4 = FUN_0056d940(param_1);
                      uVar5 = FUN_004c1cd8(&local_3f,&local_2f,*(undefined4 *)(param_1 + 8),param_1,
                                           uVar5,0xff,
                                           *(undefined4 *)
                                            (*(int *)(iVar4 + 0x7894) + 0x84 +
                                            *(int *)(param_1 + 0x34) * 300),puVar11);
                      *(undefined4 *)(param_1 + 0x24) = uVar5;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

