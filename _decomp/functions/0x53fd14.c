// rea decompile_all
// name: FUN_0053fd14
// address: 0x53fd14
// body: available
// range: 0x53fd14-0x5403b4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053fd14(int param_1,int param_2)

{
  uint uVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  HRGN pHVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined1 uVar13;
  byte bVar14;
  undefined4 auStackY_17fc [1519];
  HWND pHVar15;
  UINT UVar16;
  undefined4 uVar17;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  bVar14 = 0;
  if ((*(char *)(param_1 + 0x248) == '\0') &&
     ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 1) == 0)) {
    cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264));
    if (cVar2 != '\0') {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      BVar4 = IsZoomed(pHVar3);
      if (((BVar4 == 0) && ((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 2) != 2)) &&
         ((*(int *)(*(int *)(param_2 + 8) + 8) != 0 || (*(int *)(*(int *)(param_2 + 8) + 0xc) != 0))
         )) {
        iVar8 = *(int *)(param_2 + 8);
        iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        cVar2 = FUN_00569920(*(undefined4 *)(iVar5 + 0xc4),2);
        if ((((cVar2 != '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\0')) &&
            (*(int *)(param_1 + 0x280) == 0)) &&
           ((cVar2 = FUN_005348a4(param_1), cVar2 != '\0' &&
            (cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264)), cVar2 != '\0')))) {
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          BVar4 = IsWindowVisible(pHVar3);
          if (BVar4 != 0) {
            FUN_0053cfe4(param_1,1);
          }
        }
        if ((*(char *)(param_1 + 0x4b) != '\0') &&
           (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0')) {
          FUN_0051996c(*(undefined4 *)(param_1 + 0x264),&local_20);
          if (*(int *)(param_1 + 0x280) == 0) {
            FUN_005347e8(iVar8 + 8,local_18,*(undefined4 *)(param_1 + 0x4c),
                         *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x48));
            FUN_005347e8(iVar8 + 0xc,local_14,*(undefined4 *)(param_1 + 0x4c),
                         *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x4c));
            FUN_005347e8(iVar8 + 8,local_20,*(undefined4 *)(param_1 + 0x4c),0);
            FUN_005347e8(iVar8 + 0xc,local_1c,*(undefined4 *)(param_1 + 0x4c),0);
          }
          else {
            iVar5 = FUN_00530968(*(int *)(param_1 + 0x280));
            iVar5 = iVar5 + *(int *)(*(int *)(param_1 + 0x264) + 0x48);
            iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x34));
            FUN_005347e8(iVar8 + 8,local_18,*(undefined4 *)(param_1 + 0x4c),
                         iVar5 + *(int *)(*(int *)(iVar6 + 0x7888) + 0x4c));
            iVar6 = FUN_00530968(*(undefined4 *)(param_1 + 0x280));
            iVar5 = *(int *)(*(int *)(param_1 + 0x264) + 0x4c);
            iVar7 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x34));
            FUN_005347e8(iVar8 + 0xc,local_14,*(undefined4 *)(param_1 + 0x4c),
                         iVar6 + iVar5 + *(int *)(*(int *)(iVar7 + 0x7888) + 0x54));
            iVar5 = FUN_00530968(*(undefined4 *)(param_1 + 0x280));
            iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x34));
            FUN_005347e8(iVar8 + 8,local_20,*(undefined4 *)(param_1 + 0x4c),
                         *(int *)(*(int *)(iVar6 + 0x7888) + 0x48) - iVar5);
            iVar5 = FUN_0053092c(*(undefined4 *)(param_1 + 0x280));
            iVar6 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x34));
            FUN_005347e8(iVar8 + 0xc,local_1c,*(undefined4 *)(param_1 + 0x4c),
                         -*(int *)(*(int *)(iVar6 + 0x7888) + 0x50) - iVar5);
          }
        }
        uVar1 = *(uint *)(param_1 + 0x244);
        if ((uVar1 & 0x6000) != 0) {
          puVar11 = (undefined4 *)(param_1 + 0xec + (uint)bVar14 * -8);
          puVar12 = puVar11 + (uint)bVar14 * -2 + 1;
          auStackY_17fc[(uint)bVar14 * -2 + 0x5f8] = *puVar11;
          auStackY_17fc[(uint)bVar14 * -2 + (uint)bVar14 * -2 + 0x5f9] = *puVar12;
          (auStackY_17fc + (uint)bVar14 * -2 + (uint)bVar14 * -2 + 0x5f9)[(uint)bVar14 * -2 + 1] =
               puVar12[(uint)bVar14 * -2 + 1];
          if ((uVar1 & 0x2000) == 0x2000) {
            iVar8 = *(int *)(param_2 + 8);
            if (*(int *)(*(int *)(param_1 + 0x264) + 0x44) == *(int *)(iVar8 + 0xc)) {
              *(undefined4 *)(iVar8 + 0xc) = *(undefined4 *)(param_1 + 0xec);
              *(int *)(iVar8 + 0x14) =
                   *(int *)(iVar8 + 0x14) -
                   (*(int *)(param_1 + 0xec) - *(int *)(*(int *)(param_1 + 0x264) + 0x44));
            }
            else {
              *(int *)(iVar8 + 0x14) = *(int *)(param_1 + 0xec) + *(int *)(param_1 + 0xf4);
            }
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xffffdfff;
          }
          if ((*(uint *)(param_1 + 0x244) & 0x4000) == 0x4000) {
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xffffbfff;
          }
          *(undefined4 *)(param_2 + 0xc) = 0;
          return;
        }
      }
    }
    iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if ((((iVar8 != 0) && (cVar2 = FUN_0050c03c(), cVar2 != '\0')) &&
        (*(char *)(param_1 + 0x68) != '\0')) && (*(char *)(param_1 + 0x23a) == '\0')) {
      if ((((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 0x80) == 0x80) ||
          (*(int *)(*(int *)(param_2 + 8) + 8) == -32000)) &&
         (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0)) {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        BVar4 = IsIconic(pHVar3);
        if (BVar4 == 0) {
          iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          if ((((*(char *)(iVar8 + 0x7886) != '\x02') && (*(char *)(param_1 + 0x85) != '\0')) &&
              (iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
              *(char *)(*(int *)(*(int *)(iVar8 + 0x6c) + 0x10) + 6) != '\0')) &&
             (((*(uint *)(param_1 + 0x244) & 0x200) != 0x200 &&
              (*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0)))) {
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x200;
            uVar9 = FUN_00530580(param_1,1);
            *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c) = uVar9;
            iVar8 = *(int *)(param_1 + 0x280);
            if (iVar8 == 0) {
              FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              uVar9 = FUN_0052f7e0();
              *(undefined4 *)(param_1 + 0xe0) = uVar9;
            }
            else {
              *(undefined1 *)(iVar8 + 0x28) = 1;
              if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
                uVar13 = 0xff;
              }
              else {
                uVar13 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
              }
              BVar4 = 0;
              pHVar10 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
              pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar8 + 0x18));
              SetWindowRgn(pHVar3,pHVar10,BVar4);
              uVar17 = 0;
              uVar9 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              FUN_0052f6bc(uVar9,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),uVar13,uVar17);
              UVar16 = 0x65b;
              iVar7 = 0;
              iVar6 = 0;
              iVar8 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
              iVar5 = *(int *)(iVar8 + 0x44);
              iVar8 = *(int *)(iVar8 + 0x40);
              pHVar15 = (HWND)0x0;
              pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              SetWindowPos(pHVar3,pHVar15,iVar8,iVar5,iVar6,iVar7,UVar16);
            }
          }
        }
        else if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22b) != '\x01') &&
                (*(int *)(*(int *)(param_2 + 8) + 8) == -32000)) {
          (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          FUN_00474dc0(*(undefined4 *)(param_1 + 0x264),1);
          FUN_0052f9ec(param_1);
          return;
        }
      }
      else {
        *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffdff;
        if ((((*(int *)(param_1 + 0x280) != 0) && (*(int *)(*(int *)(param_1 + 0x280) + 0x18) != 0))
            && (((*(int *)(*(int *)(param_2 + 8) + 0x10) != 0 &&
                 (((*(int *)(*(int *)(param_2 + 8) + 0x14) != 0 &&
                   ((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 0x10) == 0x10)) &&
                  ((*(uint *)(param_1 + 0x244) & 0x100) != 0x100)))) &&
                (((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 2) != 2 &&
                 ((*(uint *)(*(int *)(param_2 + 8) + 0x18) & 1) != 1)))))) &&
           ((((*(int *)(*(int *)(param_2 + 8) + 0x10) < *(int *)(param_1 + 0x218) ||
              (*(int *)(*(int *)(param_2 + 8) + 0x14) < *(int *)(param_1 + 0x21c))) &&
             ((*(int *)(param_1 + 0x23c) == 0 ||
              ((*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x80) + 0x24) == '\0' &&
               (*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) + 0x24) == '\0')))))) &&
            (cVar2 = FUN_00460e20(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18)), cVar2 != '\0')
            ))) {
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          BVar4 = IsIconic(pHVar3);
          if (BVar4 == 0) {
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 1;
            BVar4 = 0;
            pHVar10 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),
                                         *(undefined4 *)(*(int *)(param_2 + 8) + 0x10),
                                         *(undefined4 *)(*(int *)(param_2 + 8) + 0x14));
            pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
            SetWindowRgn(pHVar3,pHVar10,BVar4);
            if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) != 0) {
              UVar16 = 0x61b;
              iVar7 = 0;
              iVar6 = 0;
              iVar5 = 0;
              iVar8 = 0;
              pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              pHVar15 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
              SetWindowPos(pHVar15,pHVar3,iVar8,iVar5,iVar6,iVar7,UVar16);
            }
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffffe;
          }
          else {
            *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
            FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
          }
        }
      }
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  return;
}

