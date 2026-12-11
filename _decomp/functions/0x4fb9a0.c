// rea decompile_all
// name: FUN_004fb9a0
// address: 0x4fb9a0
// body: available
// range: 0x4fb9a0-0x4fc544 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4fb9c2 (push 0x4fc545 followed by fs-segment stack chaining); handler 0x4fc545 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fb9a0(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  BOOL BVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  int *piVar17;
  undefined4 uStack_f4;
  undefined1 *puStack_f0;
  undefined1 *puStack_ec;
  undefined1 local_dc [16];
  undefined1 local_cc [16];
  undefined1 local_bc [16];
  undefined1 local_ac [16];
  undefined1 local_9c [16];
  undefined1 local_8c [8];
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  undefined4 local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  undefined1 local_58 [16];
  undefined1 local_48 [32];
  undefined1 local_28;
  char local_22;
  char local_21;
  int local_20;
  undefined1 local_14 [16];
  
  puStack_ec = local_14 + 0x10;
  local_70 = 0;
  puStack_f0 = &LAB_004fc545;
  uStack_f4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_f4;
  puVar15 = local_14 + 0x10;
  local_20 = param_1;
  if ((*(uint *)(param_1 + 0x17c) & 0x80) == 0x80) goto LAB_004fc52f;
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0x189,param_1 + 0x24,
               param_1 + 0x199,param_1 + 0x2c);
  iVar12 = *(int *)(local_20 + 0x19d);
  if (*(int *)(local_20 + 0xbc) == 0) {
    FUN_00407b64(0,0,0,&local_6c,0);
  }
  else {
    FUN_0054bb70(*(int *)(local_20 + 0xbc),&local_6c);
    iVar2 = FUN_0053092c(*(undefined4 *)(local_20 + 0xbc));
    iVar3 = FUN_00530968(*(undefined4 *)(local_20 + 0xbc));
    iVar12 = iVar12 + iVar2 + iVar3 + local_68 + local_60;
  }
  local_74 = *(int *)(local_20 + 0x199);
  BVar4 = IsIconic(*(HWND *)(local_20 + 0x54));
  local_22 = '\x01' - (BVar4 == 0);
  if ((*(int *)(local_20 + 0xbc) != 0) && (local_22 == '\0')) {
    iVar2 = FUN_00530968(*(int *)(local_20 + 0xbc));
    local_74 = local_74 + iVar2 * 2 + local_6c + local_64;
  }
  piVar17 = *(int **)(*(int *)(local_20 + 0x6c) + 0x4c);
  if (piVar17 == (int *)0x0) {
    uVar5 = FUN_00515d88(local_74,iVar12);
    *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c) = uVar5;
  }
  else {
    (**(code **)(*piVar17 + 0x40))(piVar17,local_74);
    piVar17 = *(int **)(*(int *)(local_20 + 0x6c) + 0x4c);
    (**(code **)(*piVar17 + 0x34))(piVar17,iVar12);
  }
  iVar2 = FUN_00530854(*(undefined4 *)(local_20 + 0x54),*(undefined4 *)(local_20 + 0xbc),0);
  iVar3 = FUN_004fadf0(local_20,1);
  local_5c = iVar2 + iVar3 + local_68;
  if (local_22 == '\0') {
    FUN_00407b64(local_6c,local_68,local_74 - local_64,local_58,iVar12 - local_60);
  }
  else {
    FUN_00407b64(local_6c,local_68,local_74 - local_64,local_58,(local_5c + 1) - local_60);
  }
  uVar5 = 0xffffffff;
  puVar15 = puStack_ec;
  if (*(char *)(*(int *)(local_20 + 0x6c) + 0x80) == '\0') goto LAB_004fc52f;
  *(undefined1 *)(local_20 + 0x188) = 1;
  local_28 = 0;
  uVar6 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
  cVar1 = FUN_005606e4(uVar6,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x34));
  if (cVar1 != '\0') {
    if (*(int *)(local_20 + 0xbc) == 0) {
LAB_004fbba2:
      local_21 = '\0';
    }
    else {
      iVar2 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
      if (*(int *)(*(int *)(iVar2 + 0x7888) + 0x44) != 1) goto LAB_004fbba2;
      local_21 = '\x01';
    }
    if (local_21 == '\0') {
      uVar7 = FUN_004fb088(local_20);
      uVar7 = uVar7 & 0x7f;
      puVar15 = local_58;
      FUN_00407b80(0,0,local_8c,puVar15,uVar7);
      FUN_0050ef70(*(undefined4 *)(local_20 + 0x6c),PTR_DAT_00786d20,0,0,0,0,
                   *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),local_8c,puVar15,uVar7);
    }
    else {
      uVar7 = FUN_004fb088(local_20);
      FUN_00407b80(0,0,local_8c,local_58,uVar7 & 0x7f);
      puVar15 = local_8c;
      uVar6 = *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c);
      uVar8 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
      FUN_0050d55c(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x34),
                   *(undefined4 *)(*(int *)(local_20 + 0x6c) + 8),PTR_DAT_00786d20,0xff00ff,
                   0xffffffff,0xffffffff,uVar8,uVar6,puVar15);
    }
    puVar15 = local_48;
    uVar6 = FUN_004fb2f8(local_20);
    uVar8 = FUN_004fb2ac(local_20);
    FUN_0055af0c(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),uVar8,uVar6,puVar15);
    if (local_21 == '\0') {
      FUN_004fb36c();
    }
    if (*(int *)(local_20 + 0xbc) != 0) {
      cVar1 = FUN_004fb088(local_20);
      if (cVar1 == '\0') {
        iVar2 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
        *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c) = *(undefined4 *)(iVar2 + 0x7a8c);
      }
      else {
        iVar2 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
        *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c) = *(undefined4 *)(iVar2 + 0x7a88);
      }
      if (*(int *)(*(int *)(local_20 + 0xbc) + 0x2c) != 0) {
        if (local_21 == '\0') {
          local_84 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
          if (*(int *)(local_84 + 0x78a0) < 0) {
            iVar2 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
            local_7c = (int)(iVar2 - 1U) >> 1;
            if (local_7c < 0) {
              local_7c = local_7c + (uint)((iVar2 - 1U & 1) != 0);
            }
            uVar6 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x20))();
            puVar15 = local_9c;
            uVar8 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
            FUN_00407b64(0,0,uVar8,puVar15,uVar6);
            puVar15 = local_9c;
            FUN_00407b64(local_7c,local_7c,local_7c,local_ac,local_7c);
            puVar16 = local_ac;
            FUN_004fe874(local_20,local_bc);
            puVar13 = local_bc;
            FUN_00407b64(1,1,1,local_cc,1);
            puVar14 = local_cc;
            uVar8 = 0;
            uVar6 = 0;
            FUN_00407b64(0,0,local_74,local_dc,iVar12);
            FUN_0050f8dc(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                         *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_dc,uVar6,uVar8,
                         puVar14,puVar13,puVar16,puVar15);
          }
          else {
            uVar6 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x20))();
            puVar15 = local_9c;
            uVar8 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
            FUN_00407b64(0,0,uVar8,puVar15,uVar6);
            puVar15 = local_9c;
            FUN_00407b64((int)*(short *)(*(int *)(local_84 + 0x788c) + 0x2c +
                                        *(int *)(local_84 + 0x78a0) * 0x38),
                         (int)*(short *)(*(int *)(local_84 + 0x788c) + 0x2e +
                                        *(int *)(local_84 + 0x78a0) * 0x38),
                         (int)*(short *)(*(int *)(local_84 + 0x788c) + 0x30 +
                                        *(int *)(local_84 + 0x78a0) * 0x38),local_ac,
                         (int)*(short *)(*(int *)(local_84 + 0x788c) + 0x32 +
                                        *(int *)(local_84 + 0x78a0) * 0x38));
            puVar16 = local_ac;
            FUN_004fe874(local_20,local_bc);
            puVar13 = local_bc;
            FUN_00407b64(1,1,1,local_cc,1);
            puVar14 = local_cc;
            uVar8 = 0;
            uVar6 = 0;
            FUN_00407b64(0,0,local_74,local_dc,iVar12);
            FUN_0050f8dc(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                         *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_dc,uVar6,uVar8,
                         puVar14,puVar13,puVar16,puVar15);
          }
          if (-1 < *(int *)(*(int *)(local_20 + 0x6c) + 0x30)) {
            cVar1 = FUN_005606c0(local_84,*(undefined4 *)(local_20 + 0x1b8));
            if (cVar1 != '\0') {
              uVar5 = *(undefined4 *)
                       (*(int *)(local_84 + 0x7894) + 0x88 + *(int *)(local_20 + 0x1b8) * 300);
            }
            cVar1 = FUN_005606c0(local_84,uVar5);
            if (cVar1 == '\0') {
              iVar2 = FUN_00568140(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
              uVar5 = FUN_00568190(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
              iVar12 = FUN_0043da8c(uVar5,8);
              iVar12 = iVar12 + local_68;
              puVar15 = local_14;
              uVar5 = FUN_005680d4(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
              iVar3 = FUN_0043da8c(uVar5,8);
              FUN_00407b64(local_6c,local_68,iVar3 + local_6c,puVar15,iVar12);
              piVar17 = &local_6c;
              iVar12 = *(int *)(local_20 + 0x6c);
              uVar5 = *(undefined4 *)(iVar12 + 0x30);
              uVar6 = FUN_0056d940(iVar12);
              FUN_00522d78(*(undefined4 *)(iVar12 + 0x4c),
                           *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_14,0xd,uVar6,
                           uVar5,piVar17);
              iVar12 = FUN_00568190(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
              iVar12 = iVar12 + local_68;
              puVar15 = local_14;
              iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
              iVar3 = iVar3 - local_64;
              iVar9 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
              FUN_00407b64((iVar9 - local_64) - iVar2,local_68,iVar3,puVar15,iVar12);
              piVar17 = *(int **)(*(int *)(local_20 + 0xbc) + 0x2c);
              iVar12 = (**(code **)(*piVar17 + 0x2c))();
              uVar5 = FUN_0043db50(0,(iVar12 - local_64) - iVar2);
              FUN_00407b80(uVar5,local_68,local_8c);
              puVar15 = local_8c;
              uVar5 = *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30);
              uVar6 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
              FUN_00522d78(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),piVar17,local_14,0xe,
                           uVar6,uVar5,puVar15);
            }
            else {
              iVar12 = FUN_00568140(local_84,uVar5);
              iVar2 = FUN_00568190(local_84,uVar5);
              iVar2 = iVar2 + local_68;
              puVar15 = local_14;
              iVar3 = FUN_005680d4(local_84,uVar5);
              FUN_00407b64(local_6c,local_68,iVar3 + local_6c,puVar15,iVar2);
              piVar17 = &local_6c;
              uVar6 = uVar5;
              uVar8 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
              FUN_00522d78(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                           *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_14,0xd,uVar8,
                           uVar6,piVar17);
              iVar2 = FUN_00568190(local_84,uVar5);
              iVar2 = iVar2 + local_68;
              puVar15 = local_14;
              iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
              iVar3 = iVar3 - local_64;
              iVar9 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
              FUN_00407b64((iVar9 - local_64) - iVar12,local_68,iVar3,puVar15,iVar2);
              iVar2 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
              uVar6 = FUN_0043db50(0,(iVar2 - local_64) - iVar12);
              FUN_00407b80(uVar6,local_68,local_8c);
              puVar15 = local_8c;
              uVar6 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
              FUN_00522d78(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                           *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_14,0xe,uVar6,
                           uVar5,puVar15);
            }
            iVar12 = FUN_00568084(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
            iVar2 = FUN_00568140(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
            iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x20))();
            iVar3 = iVar3 - local_60;
            puVar15 = local_14;
            iVar9 = FUN_005680d4(local_84,*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30));
            iVar9 = iVar9 + local_6c;
            iVar10 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x20))();
            FUN_00407b64(local_6c,(iVar10 - local_60) - iVar12,iVar9,puVar15,iVar3);
            iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x20))();
            uVar5 = FUN_0043db50(0,(iVar3 - local_60) - iVar12);
            FUN_00407b80(local_6c,uVar5,local_8c);
            puVar15 = local_8c;
            uVar5 = *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30);
            uVar6 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
            FUN_00522d78(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                         *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_14,0x10,uVar6,uVar5
                         ,puVar15);
            iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x20))();
            iVar3 = iVar3 - local_60;
            puVar15 = local_14;
            iVar9 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
            iVar9 = iVar9 - local_64;
            iVar10 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x20))();
            iVar10 = (iVar10 - local_60) - iVar12;
            iVar11 = (**(code **)(**(int **)(*(int *)(local_20 + 0x6c) + 0x4c) + 0x2c))();
            FUN_00407b64((iVar11 - local_64) - iVar2,iVar10,iVar9,puVar15,iVar3);
            iVar3 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x20))();
            uVar5 = FUN_0043db50(0,(iVar3 - local_60) - iVar12);
            iVar12 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
            uVar6 = FUN_0043db50(0,(iVar12 - local_64) - iVar2);
            FUN_00407b80(uVar6,uVar5,local_8c);
            puVar15 = local_8c;
            uVar5 = *(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x30);
            uVar6 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
            FUN_00522d78(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                         *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_14,0x11,uVar6,uVar5
                         ,puVar15);
          }
        }
        else {
          iVar2 = FUN_0056d940(*(undefined4 *)(local_20 + 0x6c));
          local_80 = *(int *)(iVar2 + 0x78a0);
          local_78 = (int)(short)(*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + local_80 * 0x38) & 1
                                 );
          uVar5 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x20))();
          puVar15 = local_9c;
          uVar6 = (**(code **)(**(int **)(*(int *)(local_20 + 0xbc) + 0x2c) + 0x2c))();
          FUN_00407b64(0,0,uVar6,puVar15,uVar5);
          puVar15 = local_9c;
          FUN_00407b64((int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x2c + local_80 * 0x38),
                       (int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x2e + local_80 * 0x38),
                       (int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x30 + local_80 * 0x38),local_ac,
                       (int)*(short *)(*(int *)(iVar2 + 0x788c) + 0x32 + local_80 * 0x38));
          puVar16 = local_ac;
          iVar2 = FUN_00530900(*(undefined4 *)(local_20 + 0xbc));
          iVar2 = iVar2 + local_60 + 2;
          puVar13 = local_bc;
          iVar3 = FUN_00530900(*(undefined4 *)(local_20 + 0xbc));
          iVar3 = iVar3 + local_64;
          iVar9 = FUN_00530900(*(undefined4 *)(local_20 + 0xbc));
          FUN_00407b64(iVar9 + local_6c,local_5c,iVar3,puVar13,iVar2);
          puVar13 = local_bc;
          FUN_00407b64(local_78,local_78,local_78,local_cc,local_78);
          puVar14 = local_cc;
          uVar6 = 0;
          uVar5 = 0;
          FUN_00407b64(0,0,local_74,local_dc,iVar12);
          FUN_0050f8dc(*(undefined4 *)(*(int *)(local_20 + 0x6c) + 0x4c),
                       *(undefined4 *)(*(int *)(local_20 + 0xbc) + 0x2c),local_dc,uVar5,uVar6,
                       puVar14,puVar13,puVar16,puVar15);
          FUN_004fb36c();
        }
      }
    }
    iVar12 = *(int *)(local_20 + 0x6c);
    uVar5 = FUN_0056d940(iVar12);
    cVar1 = FUN_00530b40(*(undefined4 *)(iVar12 + 0x30),uVar5);
    if (cVar1 != '\0') {
      if (*(int **)(local_20 + 0x1a4) != (int *)0x0) {
        iVar12 = (**(code **)(**(int **)(local_20 + 0x1a4) + 0x2c))();
        if (iVar12 == local_74) goto LAB_004fc50f;
      }
      FUN_004fb1e4(local_20);
    }
LAB_004fc50f:
    iVar12 = FUN_004fadf0(local_20,1);
    if (iVar12 != 0) {
      FUN_004fc78c(local_20);
    }
  }
  *(undefined1 *)(*(int *)(local_20 + 0x6c) + 0x80) = 0;
  puVar15 = puStack_ec;
LAB_004fc52f:
  puStack_ec = puVar15;
  puVar15 = puStack_ec;
  *in_FS_OFFSET = uStack_f4;
  puStack_ec = &LAB_004fc54c;
  puStack_f0 = (undefined1 *)0x4fc544;
  FUN_004052dc(&local_70,uStack_f4,puVar15);
  return;
}

