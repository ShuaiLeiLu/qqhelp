// rea decompile_all
// name: FUN_006fa830
// address: 0x6fa830
// body: available
// range: 0x6fa830-0x6fa9c5 inclusive
// range: 0x6fa9de-0x6faef0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fa851 (push 0x6faef1 followed by fs-segment stack chaining); handler 0x6faef1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fa830(void)

{
  int iVar1;
  undefined4 *puVar2;
  bool bVar3;
  undefined1 *puVar4;
  char cVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar9;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  piVar8 = (int *)(in_stack_00000004 + -4);
  puStack_38 = &LAB_006faef1;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  bVar3 = false;
  if (*(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) == 0) {
    bVar3 = true;
    puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    puVar4 = (undefined1 *)((int)register0x00000010 + -4);
    if ((*(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
         *(int *)(*(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) +
                 0x18)) ||
       (cVar5 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                             **(undefined4 **)
                               (*(int *)(*piVar8 + 0xa0) + 8 +
                               *(int *)(in_stack_00000004 + -8) * 0x68)), puVar4 = puStack_34,
       cVar5 != '\0')) {
      puStack_34 = puVar4;
      bVar3 = true;
    }
    else {
      cVar5 = FUN_006fe88c(*piVar8,**(undefined4 **)
                                     (*(int *)(*piVar8 + 0xa0) + 8 +
                                     *(int *)(in_stack_00000004 + -8) * 0x68),0xffffffff);
      if (cVar5 == '\0') {
        iVar7 = *(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
        if (*(char *)(iVar7 + 0x7d) == '\0') {
          bVar3 = true;
        }
        else if (*(int *)(DAT_0078dc08 + 100) < *(int *)(iVar7 + 0x14)) {
          bVar3 = true;
        }
        else if ((*(char *)(*(int *)(*(int *)(*piVar8 + 0xa0) + 8 +
                                    *(int *)(in_stack_00000004 + -8) * 0x68) + 0x7e) == '\0') ||
                (*PTR_DAT_00787470 != '\0')) {
          if ((*(char *)(*(int *)(*(int *)(*piVar8 + 0xa0) + 8 +
                                 *(int *)(in_stack_00000004 + -8) * 0x68) + 0x7f) != '\0') &&
             (cVar5 = FUN_00724158(*piVar8), cVar5 == '\0')) {
            bVar3 = true;
          }
        }
        else {
          bVar3 = true;
        }
      }
    }
  }
  if (bVar3) {
    FUN_0071ea80(*piVar8);
    FUN_0071f188(*piVar8);
    FUN_0040d0a8(*(undefined4 *)(in_stack_00000004 + -0xc),&local_14);
    FUN_004055a4(&local_14,s__LandSetCmbTwo_006faf08);
    FUN_00405b74(&local_10,local_14);
    uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_10);
    switch(uVar6) {
    case 0:
      FUN_0071fb28(*piVar8,*(undefined4 *)
                            (*(int *)(*piVar8 + 0xa0) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68));
      iVar7 = FUN_00406858(*(undefined4 *)(*piVar8 + 0x284));
      if (0 < iVar7) {
        iVar1 = *(int *)(in_stack_00000004 + -0x10);
        do {
          local_8 = (int *)(*(int *)(*piVar8 + 0x284) + *(int *)(in_stack_00000004 + -0x10) * 0xc);
          local_c = *local_8;
          *(int *)(in_stack_00000004 + -0x10) = (*(int *)(in_stack_00000004 + -0x10) + 1) % iVar7;
          if ((*(int *)(local_c + 0x18) <=
               *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68))
             && (0 < local_8[2])) break;
        } while (iVar1 != *(int *)(in_stack_00000004 + -0x10));
        if (((local_c != 0) &&
            (*(int *)(local_c + 0x18) <=
             *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68)))
           && (0 < local_8[2])) {
          *(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) = local_c
          ;
          iVar7 = 5;
          local_8[2] = local_8[2] - (*(int *)(local_c + 0x58) * *(int *)(local_c + 0x5c) * 3) / 5;
        }
      }
      iVar1 = *(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      if (((iVar1 == 0) || (iVar7 = in_stack_00000004, *(char *)(iVar1 + 0x7d) == '\0')) ||
         ((iVar7 = *(int *)(*piVar8 + 0xa0),
          *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
          *(int *)(*(int *)(iVar7 + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) + 0x18) ||
          (*(int *)(DAT_0078dc08 + 100) <
           *(int *)(*(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68)
                   + 0x14))))) {
        uVar6 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(*piVar8 + 0x294),iVar7)
        ;
        *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar6;
      }
      break;
    case 1:
      FUN_0071fb28(*piVar8,*(undefined4 *)
                            (*(int *)(*piVar8 + 0xa0) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68));
      iVar7 = FUN_00406858(*(undefined4 *)(*piVar8 + 0x28c));
      if (0 < iVar7) {
        iVar1 = *(int *)(in_stack_00000004 + -0x14);
        do {
          local_8 = (int *)(*(int *)(*piVar8 + 0x28c) + *(int *)(in_stack_00000004 + -0x14) * 0xc);
          local_c = *(int *)(*(int *)(*piVar8 + 0x28c) + *(int *)(in_stack_00000004 + -0x14) * 0xc);
          *(int *)(in_stack_00000004 + -0x14) = (*(int *)(in_stack_00000004 + -0x14) + 1) % iVar7;
          if ((*(int *)(local_c + 0x18) <=
               *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68))
             && (0 < local_8[2])) break;
        } while (iVar1 != *(int *)(in_stack_00000004 + -0x14));
        if (((local_c != 0) &&
            (*(int *)(local_c + 0x18) <=
             *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68)))
           && (0 < local_8[2])) {
          *(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) = local_c
          ;
          iVar7 = 5;
          local_8[2] = local_8[2] - (*(int *)(local_c + 0x58) * *(int *)(local_c + 0x5c) * 3) / 5;
        }
      }
      iVar1 = *(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      if (((iVar1 == 0) || (iVar7 = in_stack_00000004, *(char *)(iVar1 + 0x7d) == '\0')) ||
         ((iVar7 = *(int *)(*piVar8 + 0xa0),
          *(int *)(*(int *)(*piVar8 + 0xa0) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
          *(int *)(*(int *)(iVar7 + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) + 0x18) ||
          (*(int *)(DAT_0078dc08 + 100) <
           *(int *)(*(int *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68)
                   + 0x14))))) {
        uVar6 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(*piVar8 + 0x294),iVar7)
        ;
        *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar6;
      }
      break;
    case 2:
      uVar6 = FUN_006f9b48(*(undefined4 *)
                            (*(int *)(*piVar8 + 0xa0) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68),
                           CONCAT31((int3)((uint)*(int *)(*piVar8 + 0xa0) >> 8),1));
      *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar6;
      break;
    case 3:
      uVar6 = FUN_006f9b48(*(undefined4 *)
                            (*(int *)(*piVar8 + 0xa0) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68),0);
      *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar6;
      break;
    case 4:
      uVar6 = FUN_006f9f34(*(undefined4 *)
                            (*(int *)(*piVar8 + 0xa0) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68));
      *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar6;
      break;
    case 5:
      puVar2 = *(undefined4 **)
                (*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      if (puVar2 == (undefined4 *)0x0) {
        FUN_0040d0a8(*(undefined4 *)(in_stack_00000004 + -0xc),&local_1c);
        FUN_004055a4(&local_1c,s__SeedIDTwo_006faf20);
        FUN_00405b74(&local_18,local_1c);
        uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_18);
        uVar6 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar6);
        *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar6;
        cVar5 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                             **(undefined4 **)
                               (*(int *)(*piVar8 + 0xa0) + 8 +
                               *(int *)(in_stack_00000004 + -8) * 0x68));
        if (cVar5 != '\0') {
          *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
               0;
        }
      }
      else {
        cVar5 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,*puVar2);
        if (cVar5 != '\0') {
          *(undefined4 *)(*(int *)(*piVar8 + 0xa0) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
               0;
        }
      }
      break;
    default:
      uVar9 = 0;
      uVar6 = 0;
      FUN_0040d0a8(*(undefined4 *)(in_stack_00000004 + -0xc),&local_24);
      FUN_004055a4(&local_24,s__LandSetCmbTwo_006faf08);
      FUN_00405b74(&local_20,local_24);
      iVar7 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
      (**(code **)(iVar7 + 0x38))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_20,iVar7,uVar6,uVar9);
    }
  }
  puVar4 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_006faef8;
  puStack_38 = (undefined1 *)0x6faec8;
  FUN_004052dc(&local_24,uStack_3c,puVar4);
  puStack_38 = (undefined1 *)0x6faed0;
  FUN_004059e8(&local_20);
  puStack_38 = (undefined1 *)0x6faed8;
  FUN_004052dc(&local_1c);
  puStack_38 = (undefined1 *)0x6faee0;
  FUN_004059e8(&local_18);
  puStack_38 = (undefined1 *)0x6faee8;
  FUN_004052dc(&local_14);
  puStack_38 = (undefined1 *)0x6faef0;
  FUN_004059e8(&local_10);
  return;
}

