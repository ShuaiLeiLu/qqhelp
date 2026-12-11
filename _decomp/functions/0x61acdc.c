// rea decompile_all
// name: FUN_0061acdc
// address: 0x61acdc
// body: available
// range: 0x61acdc-0x61b54c inclusive
// range: 0x61b574-0x61b58e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61ad16 (push 0x61b58f followed by fs-segment stack chaining); handler 0x61b58f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61ad47 (push 0x61b56d followed by fs-segment stack chaining); handler 0x61b56d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61ad90 (push 0x61b54d followed by fs-segment stack chaining); handler 0x61b54d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061acdc(int *param_1,byte param_2,char param_3)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  BOOL BVar9;
  uint uVar10;
  int iVar11;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar12;
  undefined4 uVar13;
  undefined4 uStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [16];
  tagRECT local_44;
  RECT local_34;
  RECT local_24;
  int local_14;
  int local_10;
  char local_a;
  byte local_9;
  undefined4 local_8;
  
  puStack_88 = local_54 + 0x50;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  puStack_8c = &LAB_0061b58f;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_94 = (undefined1 *)0x61ad21;
  local_a = param_3;
  local_9 = param_2;
  local_8 = param_1;
  cVar1 = (**(code **)(*param_1 + 0x1c))();
  puVar12 = puStack_88;
  if (cVar1 != '\0') {
    *in_FS_OFFSET = uStack_90;
    puStack_88 = &LAB_0061b596;
    puStack_8c = (undefined1 *)0x61b58e;
    FUN_00405300(&local_78,9,puVar12);
    return;
  }
  puStack_94 = (undefined1 *)0x61ad31;
  FUN_0061ca24(local_8);
  puStack_94 = (undefined1 *)0x61ad3c;
  FUN_0042922c(local_8[0xe]);
  puStack_98 = &LAB_0061b56d;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  uStack_a0 = 0;
  uStack_a4 = 0;
  puStack_a8 = (undefined1 *)0x0;
  puStack_ac = local_54;
  puStack_b0 = (undefined1 *)0x61ad5f;
  puStack_94 = local_54 + 0x50;
  FUN_0042742c(0,0,0);
  puStack_a8 = local_54;
  puStack_ac = (undefined1 *)0x61ad70;
  FUN_004077e0(&PTR_DAT_0060ec10,&local_58);
  puStack_ac = (undefined1 *)local_58;
  puStack_b0 = (undefined1 *)0x61ad85;
  FUN_004045b4(local_8,local_8,0);
  puStack_b4 = &LAB_0061b54d;
  uStack_b8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b8;
  local_10 = 0;
  puStack_b0 = local_54 + 0x50;
  local_14 = FUN_00612f1c(local_8[0xb]);
  local_14 = local_14 * 6;
  if ((local_9 & 8) != 0) {
    iVar5 = FUN_0061c578(local_8);
    if (0 < *(int *)(iVar5 + 8)) {
      piVar6 = (int *)FUN_0061c578(local_8);
      (**(code **)(*piVar6 + 0x18))();
    }
    iVar5 = FUN_00612f1c(local_8[0xb]);
    if (-1 < iVar5 + -1) {
      iVar11 = 0;
      do {
        local_10 = local_10 + 1;
        iVar7 = FUN_0061964c(local_8[0xb],iVar11);
        if (0 < *(int *)(*(int *)(iVar7 + 0x20) + 8)) {
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          (**(code **)(**(int **)(iVar7 + 0x20) + 0x18))();
          iVar7 = MulDiv(local_10,100,local_14);
          uVar13 = 0;
          FUN_0042742c(0,0,0,local_54,0);
          puVar12 = local_54;
          FUN_004077e0(&PTR_DAT_0060ec10,&local_5c);
          FUN_004045b4(local_8,local_8,1,local_5c,puVar12,uVar13,iVar7);
        }
        iVar11 = iVar11 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if ((local_9 & 4) == 0) {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    local_10 = local_10 + iVar5 * 2;
  }
  else {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    if (-1 < iVar5 + -1) {
      iVar11 = 0;
      do {
        local_10 = local_10 + 1;
        iVar7 = FUN_0061964c(local_8[0xb],iVar11);
        if (*(char *)(iVar7 + 0x34) != '\0') {
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          uVar13 = *(undefined4 *)(iVar7 + 0x1c);
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          uVar8 = FUN_00618b34(*(undefined4 *)(iVar7 + 0x38));
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          cVar1 = FUN_0061acc4(*(undefined4 *)(iVar7 + 0x18),uVar8,uVar13);
          if (cVar1 == '\0') {
            iVar7 = FUN_0061964c(local_8[0xb],iVar11);
            FUN_00618b20(*(undefined4 *)(iVar7 + 0x38),0);
            iVar7 = MulDiv(local_10,100,local_14);
            uVar13 = 0;
            FUN_0042742c(0,0,0,local_54,0);
            puVar12 = local_54;
            FUN_004077e0(&PTR_DAT_0060ec10,&local_60);
            FUN_004045b4(local_8,local_8,1,local_60,puVar12,uVar13,iVar7);
          }
        }
        iVar11 = iVar11 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    iVar5 = FUN_00612f1c(local_8[0xb]);
    if (-1 < iVar5 + -2) {
      iVar5 = iVar5 + -1;
      iVar11 = 0;
      do {
        local_10 = local_10 + 1;
        iVar7 = FUN_0061964c(local_8[0xb],iVar11);
        if (*(int *)(iVar7 + 0x38) != 0) {
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          cVar1 = FUN_00618bcc(*(undefined4 *)(iVar7 + 0x38));
          if (((byte)(cVar1 - 2U) < 2) &&
             (iVar7 = FUN_0061964c(local_8[0xb],iVar11 + 1), *(char *)(iVar7 + 0x34) == '\0')) {
            uVar13 = FUN_0061964c(local_8[0xb],iVar11);
            FUN_00616520(uVar13,&local_24);
            uVar13 = FUN_0061964c(local_8[0xb],iVar11 + 1);
            FUN_00616520(uVar13,&local_34);
            BVar9 = IntersectRect(&local_44,&local_24,&local_34);
            if (BVar9 != 0) {
              BVar9 = EqualRect(&local_44,&local_34);
              if (BVar9 != 0) {
                iVar7 = FUN_0061964c(local_8[0xb],iVar11);
                FUN_00618bdc(*(undefined4 *)(iVar7 + 0x38),0);
              }
              iVar7 = MulDiv(local_10,100,local_14);
              uVar13 = 0;
              FUN_0042742c(0,0,0,local_54,0);
              puVar12 = local_54;
              FUN_004077e0(&PTR_DAT_0060ec10,&local_64);
              FUN_004045b4(local_8,local_8,1,local_64,puVar12,uVar13,iVar7);
            }
          }
        }
        iVar11 = iVar11 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if ((local_9 & 2) == 0) {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    local_10 = local_10 + iVar5;
  }
  else {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    iVar5 = iVar5 + -1;
    if (0 < iVar5) {
      do {
        local_10 = local_10 + 1;
        iVar11 = iVar5;
        do {
          iVar11 = iVar11 + -1;
          if ((iVar11 < 1) ||
             (iVar7 = FUN_0061964c(local_8[0xb],iVar11), *(int *)(iVar7 + 0x38) == 0)) break;
          iVar7 = FUN_0061964c(local_8[0xb],iVar11);
          cVar1 = FUN_00618bcc(*(undefined4 *)(iVar7 + 0x38));
        } while (cVar1 == '\x03');
        uVar13 = FUN_0061964c(local_8[0xb],iVar11);
        uVar8 = FUN_0061964c(local_8[0xb],iVar5);
        FUN_006183f4(uVar8,uVar13);
        iVar11 = MulDiv(local_10,100,local_14);
        uVar13 = 0;
        FUN_0042742c(0,0,0,local_54,0);
        puVar12 = local_54;
        FUN_004077e0(&PTR_DAT_0060ec10,&local_68);
        FUN_004045b4(local_8,local_8,1,local_68,puVar12,uVar13,iVar11);
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
  }
  if ((local_9 & 1) == 0) {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    local_10 = local_10 + iVar5;
  }
  else {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    iVar5 = iVar5 + -1;
    if (-1 < iVar5) {
      do {
        local_10 = local_10 + 1;
        FUN_0061964c(local_8[0xb],iVar5);
        cVar1 = FUN_00615698();
        if ((cVar1 == '\0') &&
           (iVar11 = FUN_0061964c(local_8[0xb],iVar5), *(char *)(iVar11 + 0x34) != '\0')) {
          iVar11 = FUN_0061964c(local_8[0xb],iVar5);
          sVar3 = FUN_00618bb4(*(undefined4 *)(iVar11 + 0x38));
          FUN_0061964c(local_8[0xb],iVar5);
          FUN_00618098();
          FUN_0061964c(local_8[0xb],iVar5);
          cVar1 = FUN_00615698();
          if (cVar1 != '\0') {
            if ((0 < iVar5) &&
               (iVar11 = FUN_0061964c(local_8[0xb],iVar5 + -1), *(char *)(iVar11 + 0x34) != '\0')) {
              iVar11 = FUN_0061964c(local_8[0xb],iVar5 + -1);
              sVar4 = FUN_00618bb4(*(undefined4 *)(iVar11 + 0x38));
              uVar10 = (uint)(ushort)(sVar4 + sVar3);
              iVar11 = FUN_0061964c(local_8[0xb],iVar5 + -1);
              FUN_00618bbc(*(undefined4 *)(iVar11 + 0x38),uVar10);
            }
            FUN_00612f4c(local_8[0xb],iVar5);
          }
          iVar11 = MulDiv(local_10,100,local_14);
          uVar13 = 0;
          FUN_0042742c(0,0,0,local_54,0);
          puVar12 = local_54;
          FUN_004077e0(&PTR_DAT_0060ec10,&local_6c);
          FUN_004045b4(local_8,local_8,1,local_6c,puVar12,uVar13,iVar11);
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != -1);
    }
  }
  iVar5 = FUN_00612f1c(local_8[0xb]);
  local_10 = local_10 + iVar5;
  if ((local_9 & 4) == 0) {
    if (((local_9 & 0x10) != 0) && (local_a == '\t')) {
      FUN_004077e0(&PTR_DAT_0060ebd8,&local_74);
      FUN_0060edc0(local_74);
    }
  }
  else {
    iVar5 = FUN_00612f1c(local_8[0xb]);
    iVar5 = iVar5 + -1;
    if (-1 < iVar5) {
      do {
        iVar11 = FUN_0061964c(local_8[0xb],iVar5);
        iVar11 = FUN_00612f1c(*(undefined4 *)(iVar11 + 0x30));
        iVar11 = iVar11 + -1;
        if (-1 < iVar11) {
          do {
            iVar7 = FUN_0061964c(local_8[0xb],iVar5);
            uVar13 = FUN_006153e0(*(undefined4 *)(iVar7 + 0x30),iVar11);
            cVar1 = FUN_00404544(uVar13,PTR_PTR_0060e56c);
            if (cVar1 == '\0') {
              iVar7 = FUN_0061964c(local_8[0xb],iVar5);
              uVar13 = FUN_006153e0(*(undefined4 *)(iVar7 + 0x30),iVar11);
              cVar1 = FUN_00404544(uVar13,PTR_PTR_0060e4ac);
              if (cVar1 != '\0') goto LAB_0061b3a8;
              iVar7 = FUN_0061964c(local_8[0xb],iVar5);
              uVar13 = FUN_006153e0(*(undefined4 *)(iVar7 + 0x30),iVar11);
              cVar1 = FUN_00404544(uVar13,PTR_PTR_0060e764);
              if (cVar1 != '\0') goto LAB_0061b3a8;
              iVar7 = FUN_0061964c(local_8[0xb],iVar5);
              uVar13 = FUN_006153e0(*(undefined4 *)(iVar7 + 0x30),iVar11);
              cVar1 = FUN_00404544(uVar13,PTR_PTR_0060e838);
              if ((cVar1 != '\0') &&
                 ((0 < iVar5 || (iVar7 = FUN_00612f1c(local_8[0xb]), iVar7 == 1))))
              goto LAB_0061b3a8;
            }
            else {
LAB_0061b3a8:
              iVar7 = FUN_0061964c(local_8[0xb],iVar5);
              FUN_00612f4c(*(undefined4 *)(iVar7 + 0x30),iVar11);
            }
            iVar11 = iVar11 + -1;
          } while (iVar11 != -1);
        }
        iVar11 = FUN_0061964c(local_8[0xb],iVar5);
        if (*(int *)(iVar11 + 0x38) != 0) {
          iVar11 = FUN_0061964c(local_8[0xb],iVar5);
          uVar13 = *(undefined4 *)(iVar11 + 0x38);
          sVar3 = FUN_00618bb4(uVar13);
          if ((((sVar3 == 0) || (iVar11 = FUN_00612f1c(local_8[0xb]), iVar11 == 1)) &&
              (cVar1 = FUN_00618b18(uVar13), cVar1 == '\0')) &&
             ((cVar1 = FUN_00618bc4(uVar13), cVar1 == '\0' &&
              ((bVar2 = FUN_00618bcc(uVar13), bVar2 < 2 ||
               (iVar11 = FUN_00612f1c(local_8[0xb]), iVar11 == 1)))))) {
            FUN_004043ac(uVar13);
          }
        }
        FUN_0061964c(local_8[0xb],iVar5);
        cVar1 = FUN_00615698();
        if (cVar1 != '\0') {
          iVar11 = FUN_0061964c(local_8[0xb],iVar5);
          iVar11 = FUN_00612f1c(*(undefined4 *)(iVar11 + 0x30));
          if (iVar11 == 0) {
            FUN_0061964c(local_8[0xb],iVar5);
            FUN_004043ac();
          }
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != -1);
    }
    iVar5 = MulDiv(local_10,100,local_14);
    uVar13 = 0;
    FUN_0042742c(0,0,0,local_54,0);
    puVar12 = local_54;
    FUN_004077e0(&PTR_DAT_0060ec10,&local_70);
    FUN_004045b4(local_8,local_8,1,local_70,puVar12,uVar13,iVar5);
  }
  puVar12 = puStack_b0;
  *in_FS_OFFSET = uStack_b8;
  puStack_b0 = &LAB_0061b554;
  puStack_b4 = (undefined1 *)0x61b505;
  iVar5 = FUN_00402fe8(0,uStack_b8,puVar12);
  if (iVar5 == 0) {
    puStack_b4 = (undefined1 *)0x64;
  }
  else {
    puStack_b4 = (undefined1 *)0x0;
  }
  uStack_b8 = 0;
  FUN_0042742c(0,0,0,local_54,0);
  puVar12 = local_54;
  FUN_004077e0(&PTR_DAT_0060ec10,&local_78);
  FUN_004045b4(local_8,local_8,2,local_78,puVar12);
  return;
}

