// rea decompile_all
// name: FUN_0060c490
// address: 0x60c490
// body: available
// range: 0x60c490-0x60cc9f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60c4c7 (push 0x60cca0 followed by fs-segment stack chaining); handler 0x60cca0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0060c490(int param_1,HDC param_2,int *param_3)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  undefined1 *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  DWORD *pDVar9;
  BITMAPINFO *pBVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  undefined4 uStack_e8;
  undefined1 *puStack_e4;
  undefined1 *puStack_e0;
  undefined4 local_d0;
  undefined4 local_cc;
  uint local_c8;
  undefined4 uStack_c4;
  uint local_c0;
  undefined4 uStack_bc;
  BITMAPINFO local_b8;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  uint local_78;
  double local_74;
  double local_6c;
  char local_61;
  uint local_60;
  uint local_5c;
  int local_58;
  uint local_54;
  void *local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  uint local_3c;
  uint local_38;
  byte *local_34;
  int local_30;
  byte local_29;
  undefined4 local_28;
  int local_24;
  int local_20;
  HBITMAP local_1c;
  HGDIOBJ local_18;
  void *local_14;
  HDC local_10;
  HDC local_c;
  undefined4 local_8;
  
  bVar11 = 0;
  puStack_e0 = (undefined1 *)((int)register0x00000010 + -4);
  local_d0 = 0;
  local_cc = 0;
  local_8c = *param_3;
  local_88 = param_3[1];
  local_84 = param_3[2];
  local_80 = param_3[3];
  puStack_e4 = &LAB_0060cca0;
  uStack_e8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_e8;
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_2;
  local_8 = param_1;
  if ((local_84 != local_8c) &&
     (puVar5 = (undefined1 *)((int)register0x00000010 + -4), local_80 != local_88)) {
    FUN_0060c470(&local_8c);
    local_5c = local_84 - local_8c;
    local_60 = local_80 - local_88;
    local_20 = FUN_0060c3d4(local_8);
    if ((*(uint *)(local_20 + 0x454) == local_5c) && (*(uint *)(local_20 + 0x458) == local_60)) {
      local_61 = '\0';
    }
    else {
      local_61 = '\x01';
    }
    if (local_61 == '\0') {
      local_6c = 1.0;
      local_74 = 1.0;
    }
    else {
      local_6c = (double)local_5c / (double)*(uint *)(local_20 + 0x454);
      local_c0 = local_60;
      uStack_bc = 0;
      local_c8 = *(uint *)(local_20 + 0x458);
      uStack_c4 = 0;
      local_74 = (double)local_60 / (double)local_c8;
    }
    FUN_00403aac(&local_b8,0x2c,0);
    DAT_007854e4 = local_5c;
    _DAT_007854e8 = -local_60;
    pDVar9 = &DAT_007854e0;
    pBVar10 = &local_b8;
    for (iVar7 = 10; iVar7 != 0; iVar7 = iVar7 + -1) {
      (pBVar10->bmiHeader).biSize = *pDVar9;
      pDVar9 = pDVar9 + (uint)bVar11 * -2 + 1;
      pBVar10 = (BITMAPINFO *)((int)pBVar10 + ((uint)bVar11 * -2 + 1) * 4);
    }
    local_10 = CreateCompatibleDC((HDC)0x0);
    if (local_10 == (HDC)0x0) {
      FUN_004077e0(PTR_PTR_0078664c,&local_cc);
      FUN_0060c364(local_8,PTR_DAT_0060741c,local_cc);
    }
    local_1c = CreateDIBSection(local_10,&local_b8,0,&local_14,(HANDLE)0x0,0);
    if ((local_1c == (HBITMAP)0x0) || (local_14 == (void *)0x0)) {
      if (local_1c != (HBITMAP)0x0) {
        DeleteObject(local_1c);
      }
      DeleteDC(local_10);
      FUN_004077e0(PTR_PTR_0078664c,&local_d0);
      FUN_0060c364(local_8,PTR_DAT_0060741c,local_d0);
    }
    local_18 = SelectObject(local_10,local_1c);
    BitBlt(local_10,0,0,local_5c,local_60,local_c,local_8c,local_88,0xcc0020);
    local_40 = *(int *)(local_20 + 0x454);
    local_38 = (local_b8.bmiHeader.biBitCount * local_5c + 0x1f & 0xffffffe0) >> 3;
    local_3c = ((uint)*(ushort *)(local_20 + 0x2b) * *(int *)(local_20 + 0x454) + 0x1f & 0xffffffe0)
               >> 3;
    local_50 = local_14;
    local_4c = *(int *)(local_20 + 0x450);
    local_48 = *(int *)(local_20 + 0x448) * (*(int *)(local_20 + 0x458) + -1) +
               *(int *)(local_20 + 0x44c);
    sVar4 = *(short *)(local_20 + 0x2b);
    local_44 = local_48;
    if (((sVar4 == 1) || (sVar4 == 4)) || (sVar4 == 8)) {
      if (*(char *)(local_20 + 0x45d) == '\x04') {
        if (0 < (int)local_60) {
          local_78 = local_60;
          local_58 = 1;
          do {
            if (-1 < (int)(local_5c - 1)) {
              local_54 = 0;
              uVar8 = local_5c;
              do {
                pbVar1 = (byte *)((int)local_50 + local_54 * 4);
                local_7c = local_20 + 0x1d;
                if (local_61 == '\0') {
                  uVar6 = local_54;
                }
                else {
                  uVar6 = FUN_00403500();
                }
                pbVar1[2] = (byte)((uint)*(byte *)(local_44 + uVar6) *
                                   (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                   (0xff - (uint)*(byte *)(local_4c + uVar6)) * (uint)pbVar1[2] >> 8
                                  );
                pbVar1[1] = (byte)((uint)*(byte *)(local_44 + uVar6) *
                                   (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                   (0xff - (uint)*(byte *)(local_4c + uVar6)) * (uint)pbVar1[1] >> 8
                                  );
                *pbVar1 = (byte)((uint)*(byte *)(local_44 + uVar6) *
                                 (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                 (0xff - (uint)*(byte *)(local_4c + uVar6)) * (uint)*pbVar1 >> 8);
                local_54 = local_54 + 1;
                uVar8 = uVar8 - 1;
              } while (uVar8 != 0);
            }
            local_50 = (void *)((int)local_50 + local_38);
            if (local_61 == '\0') {
              iVar7 = local_58;
            }
            else {
              iVar7 = FUN_00403500();
            }
            local_44 = local_48 - local_3c * iVar7;
            local_4c = *(int *)(local_20 + 0x450) + local_40 * iVar7;
            local_58 = local_58 + 1;
            local_78 = local_78 - 1;
          } while (local_78 != 0);
          local_78 = 0;
        }
      }
      else {
        local_24 = FUN_006089d0(*(undefined4 *)(local_8 + 0x138),PTR_PTR_00607dd8);
        local_28 = FUN_006089d0(*(undefined4 *)(local_8 + 0x138),PTR_PTR_00607d6c);
        if (0 < (int)local_60) {
          local_78 = local_60;
          local_58 = 1;
          do {
            local_54 = 0;
            do {
              local_30 = 0;
              if (local_61 == '\0') {
                uVar8 = local_54;
              }
              else {
                uVar8 = FUN_00403500();
              }
              local_34 = (byte *)(local_44 + uVar8);
              do {
                cVar2 = *(char *)(local_20 + 0x45c);
                if (cVar2 == '\x01') {
                  uVar8 = local_54 & 0x80000007;
                  if ((int)uVar8 < 0) {
                    uVar8 = (uVar8 - 1 | 0xfffffff8) + 1;
                  }
                  local_29 = *local_34 >> (7U - (char)uVar8 & 0x1f) & 1;
                }
                else if ((cVar2 == '\x02') || (cVar2 == '\x04')) {
                  uVar8 = local_54 & 0x80000001;
                  if ((int)uVar8 < 0) {
                    uVar8 = (uVar8 - 1 | 0xfffffffe) + 1;
                  }
                  local_29 = *local_34 >> (('\x01' - (char)uVar8) * '\x04' & 0x1fU) & 0xf;
                }
                else {
                  local_29 = *local_34;
                }
                pbVar1 = (byte *)((int)local_50 + local_54 * 4);
                bVar11 = *(byte *)(local_24 + 0x15 + (uint)local_29);
                uVar8 = FUN_0060bb30(local_28,local_29);
                iVar7 = 0xff - (uint)bVar11;
                bVar3 = pbVar1[2];
                pbVar1[2] = (byte)((uVar8 >> 0x10 & 0xff) * (uint)bVar11 + 0xff +
                                   iVar7 * (uint)bVar3 >> 8);
                uVar8 = FUN_0060bb30(local_28,CONCAT31((int3)(iVar7 * (uint)bVar3 >> 8),local_29));
                bVar3 = pbVar1[1];
                pbVar1[1] = (byte)((uVar8 >> 8 & 0xff) * (uint)bVar11 + 0xff + iVar7 * (uint)bVar3
                                  >> 8);
                uVar8 = FUN_0060bb30(local_28,CONCAT31((int3)(iVar7 * (uint)bVar3 >> 8),local_29));
                *pbVar1 = (byte)((uVar8 & 0xff) * (uint)bVar11 + 0xff + iVar7 * (uint)*pbVar1 >> 8);
                local_54 = local_54 + 1;
                local_30 = local_30 + (uint)*(ushort *)(local_20 + 0x2b);
              } while (local_30 < 8);
            } while ((int)local_54 < (int)local_5c);
            local_50 = (void *)((int)local_50 + local_38);
            if (local_61 == '\0') {
              iVar7 = local_58;
            }
            else {
              iVar7 = FUN_00403500();
            }
            local_44 = local_48 - local_3c * iVar7;
            local_58 = local_58 + 1;
            local_78 = local_78 - 1;
          } while (local_78 != 0);
        }
      }
    }
    else if ((sVar4 == 0x18) && (0 < (int)local_60)) {
      local_78 = local_60;
      local_58 = 1;
      do {
        if (-1 < (int)(local_5c - 1)) {
          local_54 = 0;
          uVar8 = local_5c;
          do {
            if (local_61 == '\0') {
              uVar6 = local_54;
            }
            else {
              uVar6 = FUN_00403500();
            }
            if (*(char *)(local_4c + uVar6) != '\0') {
              if (*(char *)(local_4c + uVar6) == -1) {
                *(undefined4 *)((int)local_50 + local_54 * 4) =
                     *(undefined4 *)(local_44 + uVar6 * 3);
              }
              else {
                pbVar1 = (byte *)((int)local_50 + local_54 * 4);
                pbVar1[2] = (byte)((uint)*(byte *)(local_44 + uVar6 * 3 + 2) *
                                   (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                   (uint)(byte)~*(byte *)(local_4c + uVar6) * (uint)pbVar1[2] >> 8);
                pbVar1[1] = (byte)((uint)*(byte *)(local_44 + uVar6 * 3 + 1) *
                                   (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                   (uint)(byte)~*(byte *)(local_4c + uVar6) * (uint)pbVar1[1] >> 8);
                *pbVar1 = (byte)((uint)*(byte *)(local_44 + uVar6 * 3) *
                                 (uint)*(byte *)(local_4c + uVar6) + 0xff +
                                 (uint)(byte)~*(byte *)(local_4c + uVar6) * (uint)*pbVar1 >> 8);
              }
            }
            local_54 = local_54 + 1;
            uVar8 = uVar8 - 1;
          } while (uVar8 != 0);
        }
        local_50 = (void *)((int)local_50 + local_38);
        if (local_61 == '\0') {
          iVar7 = local_58;
        }
        else {
          iVar7 = FUN_00403500();
        }
        local_44 = local_48 - local_3c * iVar7;
        local_4c = *(int *)(local_20 + 0x450) + local_40 * iVar7;
        local_58 = local_58 + 1;
        local_78 = local_78 - 1;
      } while (local_78 != 0);
      local_78 = 0;
    }
    BitBlt(local_c,local_8c,local_88,local_5c,local_60,local_10,0,0,0xcc0020);
    SelectObject(local_10,local_18);
    DeleteObject(local_1c);
    DeleteDC(local_10);
    puVar5 = puStack_e0;
  }
  puStack_e0 = puVar5;
  puVar5 = puStack_e0;
  *in_FS_OFFSET = uStack_e8;
  puStack_e0 = &LAB_0060cca7;
  puStack_e4 = (undefined1 *)0x60cc9f;
  FUN_00405300(&local_d0,2,puVar5);
  return;
}

