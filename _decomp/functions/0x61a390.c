// rea decompile_all
// name: FUN_0061a390
// address: 0x61a390
// body: available
// range: 0x61a390-0x61a528 inclusive
// range: 0x61a548-0x61a958 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61a3a7 (push 0x61a96a followed by fs-segment stack chaining); handler 0x61a96a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61a3b5 (push 0x61a959 followed by fs-segment stack chaining); handler 0x61a959 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61a4df (push 0x61a529 followed by fs-segment stack chaining); handler 0x61a529 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061a390(int param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined1 uVar4;
  short sVar5;
  undefined4 uVar6;
  uint uVar7;
  DWORD DVar8;
  BOOL BVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_6e [6];
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  MSG local_44;
  DWORD local_28;
  DWORD local_24;
  int local_20;
  DWORD local_1c;
  DWORD local_18;
  char local_11;
  undefined4 local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_54 = auStack_6e + 0x6a;
  puStack_60 = auStack_6e + 0x6a;
  puStack_58 = &LAB_0061a96a;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_64 = &LAB_0061a959;
  puStack_68 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_68;
  puVar1 = auStack_6e + 0x6a;
  puVar2 = auStack_6e + 0x6a;
  local_8 = param_1;
  if ((*(byte *)(param_1 + 0x58) & 0x20) != 0) {
    uVar6 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x44));
    *(undefined4 *)(local_8 + 0x74) = uVar6;
    puVar1 = puStack_60;
    puVar2 = puStack_54;
  }
  puStack_54 = puVar2;
  puStack_60 = puVar1;
  *(undefined1 *)(local_8 + 0x78) = 1;
  do {
    if ((*(char *)(local_8 + 0x78) == '\0') || (*(char *)(local_8 + 0xd) != '\0')) break;
    *(undefined4 *)(local_8 + 0x60) = 0;
    FUN_0061a31c();
    *(undefined1 *)(local_8 + 0x79) = 0;
    *(undefined1 *)(local_8 + 0x78) = 0;
    local_c = 1;
    local_10 = *(undefined4 *)(local_8 + 0x60);
    local_11 = '\0';
    local_18 = (DWORD)((*(byte *)(local_8 + 0x58) & 1) == 0);
    *(undefined1 *)(local_8 + 0x65) = 1;
    local_24 = timeGetTime();
    local_1c = 0;
    do {
      if ((((local_c == 0) && ((*(byte *)(local_8 + 0x58) & 0x10) == 0)) ||
          (*(char *)(local_8 + 0xd) != '\0')) || (*(char *)(local_8 + 0x78) != '\0')) break;
      *(undefined4 *)(local_8 + 0x60) = local_10;
      if (*(char *)(local_8 + 0x79) != '\0') {
        FUN_0061a31c();
      }
      do {
        iVar11 = FUN_00612f1c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c));
        if (((iVar11 <= *(int *)(local_8 + 0x60)) || (*(char *)(local_8 + 0xd) != '\0')) ||
           (*(char *)(local_8 + 0x78) != '\0')) break;
        FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                     *(undefined4 *)(local_8 + 0x60));
        cVar3 = FUN_00615698();
        if (cVar3 != '\0') break;
        if ((int)local_18 < 1) {
          Sleep(0);
        }
        else {
          FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                       *(undefined4 *)(local_8 + 0x60));
          FUN_006162dc();
          local_28 = timeGetTime();
          if (*(int *)(local_8 + 0x5c) < 1) {
            if ((*(byte *)(local_8 + 0x58) & 1) == 0) {
              local_18 = DAT_0078553c * DAT_00785530;
            }
            else {
              local_18 = 0xffffffff;
            }
          }
          else {
            uVar6 = *in_FS_OFFSET;
            *in_FS_OFFSET = auStack_6e + -0xe;
            uVar7 = (local_28 - local_24) - local_1c;
            local_20 = (int)uVar7 >> 1;
            if (local_20 < 0) {
              local_20 = local_20 + (uint)((uVar7 & 1) != 0);
            }
            local_1c = MulDiv(local_18 * DAT_00785530 - local_20,100,*(int *)(local_8 + 0x5c));
            *in_FS_OFFSET = uVar6;
            local_18 = local_1c;
          }
          local_24 = local_28;
          if ((*(byte *)(local_8 + 0x58) & 1) == 0) {
            if ((int)local_18 < 1) {
              local_18 = 1;
            }
            local_28 = timeGetTime();
            while (((0 < (int)local_18 && (*(char *)(local_8 + 0xd) == '\0')) &&
                   (*(char *)(local_8 + 0x78) == '\0'))) {
              if ((int)local_18 < 100) {
                Sleep(local_18);
              }
              else {
                Sleep(100);
              }
              DVar8 = timeGetTime();
              local_20 = DVar8 - local_28;
              local_18 = local_18 - local_20;
              local_28 = timeGetTime();
              while (((*(char *)(local_8 + 0xd) == '\0' && (*(char *)(local_8 + 0x78) == '\0')) &&
                     (BVar9 = PeekMessageA(&local_44,(HWND)0x0,0,0,1), BVar9 != 0))) {
                if (local_44.message == 0x12) {
                  PostQuitMessage(local_44.wParam);
                  FUN_0043221c(local_8);
                }
                else {
                  TranslateMessage(&local_44);
                  DispatchMessageA(&local_44);
                }
              }
            }
          }
          else if (((0 < (int)local_18) || (*(int *)(local_8 + 0x5c) == 0)) &&
                  (DVar8 = WaitForSingleObject(*(HANDLE *)(local_8 + 0x80),local_18), DVar8 != 0x102
                  )) {
            local_1c = 0;
            local_24 = timeGetTime();
          }
        }
        if (*(char *)(local_8 + 0xd) != '\0') break;
        uVar6 = *(undefined4 *)(local_8 + 0xa0);
        FUN_0061a31c();
        if (*(char *)(local_8 + 0xd) != '\0') break;
        *(undefined1 *)(local_8 + 100) = 1;
        iVar11 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                              *(undefined4 *)(local_8 + 0x60),uVar6);
        iVar11 = FUN_00612f1c(*(undefined4 *)(iVar11 + 0x30));
        if (-1 < iVar11 + -1) {
          iVar12 = 0;
          do {
            iVar10 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                                  *(undefined4 *)(local_8 + 0x60));
            iVar10 = FUN_006153e0(*(undefined4 *)(iVar10 + 0x30),iVar12);
            cVar3 = FUN_00404544(iVar10,PTR_PTR_0060e838);
            if (cVar3 == '\0') {
              cVar3 = FUN_00404544(iVar10,PTR_PTR_0060e3d8);
              if (cVar3 != '\0') {
                uVar4 = FUN_00618bcc(iVar10);
                *(undefined1 *)(local_8 + 100) = uVar4;
              }
            }
            else if (local_11 == '\0') {
              local_11 = '\x01';
              local_c = (uint)*(ushort *)(iVar10 + 0x18);
              if (((local_c == 0) || ((*(byte *)(local_8 + 0x58) & 0x10) != 0)) &&
                 ((*(byte *)(local_8 + 0x58) & 1) != 0)) {
                local_c = 0xffffffff;
              }
              local_10 = *(undefined4 *)(local_8 + 0x60);
            }
            iVar12 = iVar12 + 1;
            iVar11 = iVar11 + -1;
          } while (iVar11 != 0);
        }
        if (*(int *)(local_8 + 0x68) == 0) {
          FUN_00619c64(local_8);
        }
        else {
          FUN_00619c64(local_8);
        }
        *(undefined1 *)(local_8 + 0x65) = *(undefined1 *)(local_8 + 100);
        if (*(char *)(local_8 + 0xd) != '\0') break;
        local_18 = DAT_00785534;
        iVar11 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                              *(undefined4 *)(local_8 + 0x60));
        if (*(int *)(iVar11 + 0x38) != 0) {
          iVar11 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                                *(undefined4 *)(local_8 + 0x60));
          sVar5 = FUN_00618bb4(*(undefined4 *)(iVar11 + 0x38));
          if (sVar5 != 0) {
            iVar11 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                                  *(undefined4 *)(local_8 + 0x60));
            uVar7 = FUN_00618bb4(*(undefined4 *)(iVar11 + 0x38));
            local_18 = uVar7 & 0xffff;
            if ((int)local_18 < (int)DAT_00785538) {
              local_18 = DAT_00785538;
            }
            if (((int)DAT_0078553c < (int)local_18) && ((*(byte *)(local_8 + 0x58) & 1) == 0)) {
              local_18 = DAT_0078553c;
            }
          }
        }
        iVar11 = *(int *)(local_8 + 0x60);
        FUN_0061a31c();
        if (*(char *)(local_8 + 0xd) != '\0') break;
        if (iVar11 == *(int *)(local_8 + 0x60)) {
          *(int *)(local_8 + 0x60) = *(int *)(local_8 + 0x60) + 1;
        }
      } while ((*(byte *)(local_8 + 0x58) & 4) != 0);
      if (0 < (int)local_c) {
        local_c = local_c - 1;
      }
    } while (DAT_0061a9b8 == (*(ushort *)(local_8 + 0x58) & DAT_0061a9b8));
  } while (*(char *)(local_8 + 0xd) == '\0');
  *(undefined4 *)(local_8 + 0x60) = 0xffffffff;
  uVar6 = *(undefined4 *)(local_8 + 0xbc);
  FUN_0061a31c();
  puVar1 = puStack_68;
  *in_FS_OFFSET = uVar6;
  puStack_68 = &LAB_0061a960;
  if ((*(byte *)(local_8 + 0x58) & 1) == 0) {
    FUN_004043ac(local_8,uVar6,puVar1);
  }
  return;
}

