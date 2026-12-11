// rea decompile_all
// name: FUN_004fdbe0
// address: 0x4fdbe0
// body: available
// range: 0x4fdbe0-0x4fe122 inclusive
// range: 0x4fe12a-0x4fe1db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4fdbfe (push 0x4fe1dc followed by fs-segment stack chaining); handler 0x4fe1dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4fdf3b (push 0x4fe123 followed by fs-segment stack chaining); handler 0x4fe123 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fdbe0(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  HDC hdc;
  BOOL BVar9;
  undefined4 uVar10;
  int iVar11;
  int *in_FS_OFFSET;
  DWORD rop;
  char *y1;
  undefined1 *rop_00;
  undefined1 auStack_72 [2];
  undefined4 local_64;
  undefined1 local_60 [47];
  tagRECT local_31;
  undefined1 local_21;
  undefined4 local_20;
  int local_1c;
  int local_18;
  int *local_14;
  int local_10;
  HDC local_c;
  undefined4 local_8;
  
  local_64 = 0;
  rop_00 = &LAB_004fe1dc;
  y1 = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)(auStack_72 + -10);
  iVar11 = 0;
  local_20 = 0;
  local_14 = (int *)0x0;
  if (param_2 == 8) {
    local_14 = (int *)(param_1 + 0xc0);
  }
  else if (param_2 == 9) {
    local_14 = (int *)(param_1 + 0xe8);
  }
  else if (param_2 == 0x14) {
    local_14 = (int *)(param_1 + 0x110);
  }
  else if (param_2 == 0x15) {
    local_14 = (int *)(param_1 + 0x138);
  }
  local_8 = param_1;
  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  if (*(char *)(*(int *)(iVar2 + 0x80) + 4) == '\0') {
    if ((local_14 == (int *)0x0) || (*local_14 == -1)) {
      if ((local_14 != (int *)0x0) && (local_14[7] != -1)) {
        FUN_004c1df8(local_14 + 7);
        local_14[7] = -1;
      }
    }
    else {
      local_21 = 0;
      iVar3 = FUN_00530800(*(undefined4 *)(local_8 + 0x54),*(undefined4 *)(local_8 + 0xbc),1);
      iVar4 = GetSystemMetrics(0x31);
      if (iVar3 + iVar4 < local_14[2]) {
        local_18 = (**(code **)(**(int **)(*(int *)(local_8 + 0x6c) + 0x4c) + 0x2c))();
        local_18 = local_18 - local_14[2];
        iVar5 = (**(code **)(**(int **)(local_8 + 0x1a8) + 0x2c))();
        iVar5 = iVar5 - local_18;
        FUN_0043b8dc(*(undefined4 *)(local_8 + 0x1a8));
        pHVar6 = (HDC)FUN_00436ed0();
        iVar7 = FUN_004fd524(local_8,local_14[1]);
        iVar8 = FUN_004fccb8(local_8,local_14);
        iVar3 = local_14[3];
        iVar4 = local_14[2];
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c));
        hdc = (HDC)FUN_00436ed0();
        BitBlt(hdc,iVar4,iVar3,iVar8,iVar7,pHVar6,iVar5,(int)y1,(DWORD)rop_00);
        if ((param_2 == 9) && (BVar9 = IsZoomed(*(HWND *)(local_8 + 0x54)), BVar9 != 0)) {
          y1 = (char *)0x4fdd73;
          local_1c = FUN_00566f04(iVar2,*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x34),
                                  s_GLOBALINFO_004fe208);
        }
        else {
          y1 = (char *)0x4fdd87;
          BVar9 = IsIconic(*(HWND *)(local_8 + 0x54));
          if (BVar9 == 0) {
            local_1c = local_14[1];
          }
          else if (param_2 == 8) {
            y1 = (char *)0x4fddb7;
            local_1c = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fe208);
            if (local_1c < 0) {
              y1 = s_BICONNORM_004fe1f4;
              local_1c = FUN_00566f04(iVar2,*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x34),
                                      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 8));
            }
          }
          else if (param_2 == 9) {
            y1 = (char *)0x4fddfa;
            local_1c = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fe208);
            if (local_1c < 0) {
              y1 = s_BICONMAX_004fe21c;
              local_1c = FUN_00566f04(iVar2,*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x34),
                                      *(undefined4 *)(*(int *)(local_8 + 0x6c) + 8));
            }
            cVar1 = FUN_004faffc(local_8);
            if (cVar1 == '\0') {
              local_21 = 1;
            }
          }
          else {
            local_1c = local_14[1];
          }
        }
        cVar1 = FUN_005606c0(iVar2,local_1c);
        if ((cVar1 != '\0') && (param_2 < 1000)) {
          FUN_004fb088(local_8);
          FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c),0,0);
          FUN_00407b80(local_14[2],local_14[3],local_60);
          FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c),local_60,*local_14);
        }
        if (*(int *)(local_8 + 0xbc) == 0) {
          local_c = GetWindowDC(*(HWND *)(local_8 + 0x54));
          local_10 = SaveDC(local_c);
          iVar3 = *in_FS_OFFSET;
          *in_FS_OFFSET = (int)(auStack_72 + -0x16);
          rop = 0xcc0020;
          iVar4 = local_14[3];
          iVar5 = local_14[2];
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c));
          pHVar6 = (HDC)FUN_00436ed0();
          iVar7 = FUN_0055aa68(local_14 + 2,0);
          iVar8 = FUN_0055aa54(local_14 + 2,0);
          BitBlt(local_c,local_14[2],local_14[3],iVar8,iVar7,pHVar6,iVar5,iVar4,rop);
          if ((*local_14 == 1) && ((param_2 - 8U < 2 || (param_2 == 0x14)))) {
            if (param_2 == 8) {
              iVar11 = *(int *)(*(int *)(iVar2 + 0x7888) + 0x84);
            }
            else if (param_2 == 9) {
              iVar11 = *(int *)(*(int *)(iVar2 + 0x7888) + 0x7c);
            }
            else if (param_2 == 0x14) {
              iVar11 = *(int *)(*(int *)(iVar2 + 0x7888) + 0x74);
            }
            if (0 < iVar11) {
              if (param_2 == 8) {
                local_20 = *(undefined4 *)(*(int *)(iVar2 + 0x7888) + 0x88);
              }
              else if (param_2 == 9) {
                local_20 = *(undefined4 *)(*(int *)(iVar2 + 0x7888) + 0x80);
              }
              else if (param_2 == 0x14) {
                local_20 = *(undefined4 *)(*(int *)(iVar2 + 0x7888) + 0x78);
              }
              GetWindowRect(*(HWND *)(local_8 + 0x54),&local_31);
              FUN_00407c24(&local_31,local_14[2],local_14[3]);
              local_31.right = FUN_0055aa54(local_14 + 2,0);
              local_31.right = local_31.right + local_31.left;
              local_31.bottom = FUN_0055aa68(local_14 + 2,0);
              local_31.bottom = local_31.bottom + local_31.top;
              if (*(char *)(*(int *)(iVar2 + 0x80) + 4) != '\0') {
                FUN_004055e8(&local_64,
                             *(undefined4 *)(*(int *)(iVar2 + 0x788c) + 8 + local_14[1] * 0x38),
                             &LAB_004fe230);
                iVar11 = FUN_004c1cd8(&local_31,&local_31,s_GLOBALINFO_004fe208,
                                      *(undefined4 *)(local_8 + 0x6c),
                                      *(undefined4 *)(local_8 + 0x54),0xff,local_20,local_64);
                local_14[7] = iVar11;
              }
            }
          }
          else if (local_14[7] != -1) {
            FUN_004c1df8(local_14 + 7);
            local_14[7] = -1;
          }
          *in_FS_OFFSET = iVar3;
          RestoreDC(local_c,local_10);
          ReleaseDC(*(HWND *)(local_8 + 0x54),local_c);
          return;
        }
        iVar11 = *(int *)(*(int *)(local_8 + 0xbc) + 0x18);
        if (iVar11 != 0) {
          uVar10 = FUN_00460b1c(iVar11);
          FUN_0052f6bc(uVar10,*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c),0xff);
        }
      }
    }
  }
  else if ((local_14 != (int *)0x0) && (*local_14 != -1)) {
    iVar11 = *local_14;
    if (iVar11 == 1) {
      FUN_00530680(local_14,1,10);
    }
    else if (iVar11 == 2) {
      FUN_00530680(local_14,2,1);
    }
    else {
      FUN_00530680(local_14,iVar11,10);
    }
  }
  *in_FS_OFFSET = (int)y1;
  FUN_004052dc(&local_64,y1,local_60 + 0x5c);
  return;
}

