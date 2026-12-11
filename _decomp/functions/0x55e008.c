// rea decompile_all
// name: FUN_0055e008
// address: 0x55e008
// body: available
// range: 0x55e008-0x55e1d4 inclusive
// range: 0x55e1dc-0x55e484 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55e027 (push 0x55e485 followed by fs-segment stack chaining); handler 0x55e485 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55e0d2 (push 0x55e1d5 followed by fs-segment stack chaining); handler 0x55e1d5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055e008(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  HDC hdc;
  uint uVar9;
  undefined4 *in_FS_OFFSET;
  bool bVar10;
  int x;
  int y;
  int x1;
  int y1;
  DWORD rop;
  undefined1 *puVar11;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_28;
  int local_24;
  int local_18;
  int local_10;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puVar11 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_40 = &LAB_0055e485;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != 0) {
    FUN_00406a34(&local_8,PTR_DAT_0055de6c,1);
    if (0 < *(int *)(*(int *)(param_1 + 0x7888) + 0x70)) {
      uVar2 = (**(code **)(**(int **)(param_1 + 0x7a80) + 0x20))();
      uVar3 = (**(code **)(**(int **)(param_1 + 0x7a80) + 0x2c))();
      piVar4 = (int *)FUN_00515d88(uVar3,uVar2);
      (**(code **)(*piVar4 + 8))(piVar4,*(undefined4 *)(param_1 + 0x7a80));
      FUN_0050bef4(piVar4,&LAB_0050c00c,param_2);
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7a80));
      pHVar5 = (HDC)FUN_00436ed0();
      iVar6 = SaveDC(pHVar5);
      uVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)register0x00000010 + -0x50;
      FUN_0055dee4(s_BICONCLOSE_0055e49c);
      FUN_0055dee4(s_BICLOSEALONE_0055e4b0);
      FUN_0055dee4(s_SICONCLOSE_0055e4c8);
      if (*(int *)(*(int *)(param_1 + 0x7888) + 0x70) == 1) {
        FUN_0055dee4(s_BICONMAX_0055e4dc);
        FUN_0055dee4(s_BICONMIN_0055e4f0);
        FUN_0055dee4(s_BICONNORM_0055e504);
        FUN_0055dee4(s_BICONHELP_0055e518);
        FUN_0055dee4(s_SICONMAX_0055e52c);
        FUN_0055dee4(s_SICONMIN_0055e540);
        FUN_0055dee4(s_SICONNORM_0055e554);
      }
      rop = 0xcc0020;
      y1 = 0;
      x1 = 0;
      FUN_0043b8dc(piVar4);
      pHVar5 = (HDC)FUN_00436ed0();
      iVar7 = (**(code **)(*piVar4 + 0x20))();
      iVar8 = (**(code **)(*piVar4 + 0x2c))();
      y = 0;
      x = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7a80));
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,iVar8,iVar7,pHVar5,x1,y1,rop);
      *in_FS_OFFSET = uVar2;
      FUN_004043ac(piVar4,uVar2,puVar11);
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x7a80));
      pHVar5 = (HDC)FUN_00436ed0();
      RestoreDC(pHVar5,iVar6);
      return;
    }
    FUN_0050bef4(*(undefined4 *)(param_1 + 0x7a80),&LAB_0050c00c,param_2);
    local_24 = FUN_00406858(*(undefined4 *)(param_1 + 0x788c));
    if (-1 < local_24 + -1) {
      local_10 = 0;
      do {
        if (*(int *)(*(int *)(param_1 + 0x788c) + local_10 * 0x38) != 0) {
          if (0 < *(int *)(*(int *)(param_1 + 0x7888) + 0x70)) {
            local_28 = FUN_00406858(local_8);
            bVar10 = false;
            if (-1 < local_28 + -1) {
              local_18 = 0;
              do {
                if (*(int *)(local_8 + local_18 * 4) == local_10) {
                  bVar10 = true;
                  break;
                }
                local_18 = local_18 + 1;
                local_28 = local_28 + -1;
              } while (local_28 != 0);
            }
            if (bVar10) goto LAB_0055e2a5;
          }
          FUN_0050bef4(*(undefined4 *)(*(int *)(param_1 + 0x788c) + local_10 * 0x38),&LAB_0050c00c,
                       param_2);
        }
LAB_0055e2a5:
        local_10 = local_10 + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    local_24 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
    if (-1 < local_24 + -1) {
      local_10 = 0;
      do {
        iVar6 = *(int *)(param_1 + 0x7894);
        local_18 = 0;
        do {
          piVar4 = (int *)(iVar6 + local_10 * 300 + 0xc + local_18 * 0x38);
          if (0 < piVar4[6]) {
            local_28 = FUN_00406858(piVar4[8]);
            if (-1 < local_28 + -1) {
              iVar7 = 0;
              do {
                iVar8 = iVar7 * 0x11;
                uVar2 = FUN_0050c6bc(param_2,*(undefined4 *)(piVar4[8] + iVar8));
                *(undefined4 *)(piVar4[8] + iVar8) = uVar2;
                uVar2 = FUN_0050c6bc(param_2,*(undefined4 *)(piVar4[8] + 4 + iVar8));
                *(undefined4 *)(piVar4[8] + 4 + iVar8) = uVar2;
                iVar7 = iVar7 + 1;
                local_28 = local_28 + -1;
              } while (local_28 != 0);
            }
          }
          if (*piVar4 != -1) {
            iVar7 = FUN_0050c6bc(param_2,*piVar4);
            *piVar4 = iVar7;
          }
          if (piVar4[0xb] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[0xb]);
            piVar4[0xb] = iVar7;
          }
          if (piVar4[1] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[1]);
            piVar4[1] = iVar7;
          }
          if (piVar4[2] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[2]);
            piVar4[2] = iVar7;
          }
          if (piVar4[3] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[3]);
            piVar4[3] = iVar7;
          }
          if (piVar4[4] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[4]);
            piVar4[4] = iVar7;
          }
          if (piVar4[5] != -1) {
            iVar7 = FUN_0050c6bc(param_2,piVar4[5]);
            piVar4[5] = iVar7;
          }
          local_18 = local_18 + 1;
        } while (local_18 != 2);
        local_10 = local_10 + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    uVar2 = FUN_0050c6bc(param_2,*(undefined4 *)(*(int *)(param_1 + 0x7888) + 0x20));
    *(undefined4 *)(*(int *)(param_1 + 0x7888) + 0x20) = uVar2;
    uVar9 = 0;
    do {
      bVar10 = (byte)uVar9 < 0x1f;
      if ((byte)uVar9 < 0x20) {
        bVar10 = ((byte)(&DAT_0077afbc)[(int)(uVar9 & 0x7f) >> 3] >> (uVar9 & 7) & 1) != 0;
      }
      if (bVar10) {
        uVar2 = FUN_0050c6bc(param_2,*(undefined4 *)(param_1 + 0x7ab4 + (uVar9 & 0x7f) * 4));
        *(undefined4 *)(param_1 + 0x7ab4 + (uVar9 & 0x7f) * 4) = uVar2;
      }
      uVar9 = uVar9 + 1;
    } while ((char)uVar9 != '\x1c');
    FUN_00406a34(&local_8,PTR_DAT_0055de6c,1);
    puVar1 = puStack_3c;
  }
  puStack_3c = puVar1;
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0055e48c;
  puStack_40 = (undefined1 *)0x55e484;
  FUN_00406b60(&local_8,PTR_DAT_0055de6c,puVar1);
  return;
}

