// rea decompile_all
// name: FUN_00684714
// address: 0x684714
// body: available
// range: 0x684714-0x684be9 inclusive
// range: 0x684bf4-0x684c0f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684739 (push 0x684c32 followed by fs-segment stack chaining); handler 0x684c32 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684758 (push 0x684c10 followed by fs-segment stack chaining); handler 0x684c10 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684766 (push 0x684bea followed by fs-segment stack chaining); handler 0x684bea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00684714(undefined4 param_1,int *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 unaff_EBX;
  int iVar8;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_14;
  undefined1 local_10 [12];
  
  local_24 = local_10 + 0xc;
  iVar7 = 6;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_00684c32;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = (undefined1 *)0x68474d;
  FUN_00496674(param_2[0x8b]);
  local_34 = &LAB_00684c10;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  puStack_40 = &LAB_00684bea;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  iVar7 = 0;
  local_3c = local_10 + 0xc;
  local_30 = local_10 + 0xc;
  local_14 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00787630 + 4));
  (**(code **)(*param_2 + 0xd8))();
  if (-1 < local_14 + -1) {
    iVar8 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4);
      if ((((*(char *)(iVar5 + 0x7d) != '\0') && (*(int *)(iVar5 + 0x18) == 0)) &&
          (*(int *)(iVar5 + 0x14) <= *(int *)(*(int *)PTR_DAT_0078692c + 100))) &&
         ((*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x7e) == '\0' ||
          (*PTR_DAT_00787470 != '\0')))) {
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x7f) != '\0')
        {
          cVar4 = FUN_00724158(*(undefined4 *)PTR_DAT_0078692c);
          if (cVar4 == '\0') goto LAB_00684bc7;
        }
        FUN_0040d0a8(iVar7 + 1,local_10 + -8);
        (**(code **)(*param_2 + 0xd4))
                  (param_2,unaff_EBX,
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4));
        iVar5 = *(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4);
        if (*(char *)(iVar5 + 0x7e) == '\0') {
          if (*(char *)(iVar5 + 0x80) == '\0') {
            if (*(char *)(iVar5 + 0x7f) == '\0') {
              iVar5 = FUN_00496590(param_2[0x8b],iVar7);
              (**(code **)(**(int **)(iVar5 + 8) + 0x38))
                        (*(int **)(iVar5 + 8),
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10));
            }
            else {
              iVar5 = FUN_00496590(param_2[0x8b],iVar7);
              piVar1 = *(int **)(iVar5 + 8);
              FUN_004055e8(&local_24,s__VIP__00684c68,
                           *(undefined4 *)
                            (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10));
              (**(code **)(*piVar1 + 0x38))(piVar1,local_24);
            }
          }
          else {
            iVar5 = FUN_00496590(param_2[0x8b],iVar7);
            piVar1 = *(int **)(iVar5 + 8);
            FUN_004055e8(local_10 + -0x10,&DAT_00684c58,
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10));
            (**(code **)(*piVar1 + 0x38))(piVar1,unaff_EDI);
          }
        }
        else {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          piVar1 = *(int **)(iVar5 + 8);
          FUN_004055e8(local_10 + -0xc,&DAT_00684c48,
                       *(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x10));
          (**(code **)(*piVar1 + 0x38))(piVar1,unaff_ESI);
        }
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x14),
                     &local_28);
        puVar2 = local_28;
        iVar5 = FUN_00496590(param_2[0x8b],iVar7);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar2);
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x28),
                     &local_2c);
        uVar3 = local_2c;
        iVar5 = FUN_00496590(param_2[0x8b],iVar7);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x58),
                     &local_30);
        puVar2 = local_30;
        iVar5 = FUN_00496590(param_2[0x8b],iVar7);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar2);
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x150),
                     &local_34);
        puVar2 = local_34;
        iVar5 = FUN_00496590(param_2[0x8b],iVar7);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),puVar2);
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x1d) == '\0')
        {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        else {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00684c78);
        }
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x1c) == '\0')
        {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        else {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00684c78);
        }
        if (*(char *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x24) == '\0')
        {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        else {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00684c78);
        }
        iVar5 = *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x134);
        if (iVar5 < 1) {
          iVar5 = FUN_00496590(param_2[0x8b],iVar7);
          piVar1 = *(int **)(iVar5 + 8);
          FUN_004055e8(&local_3c,&DAT_00684c84,
                       *(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x148));
          (**(code **)(*piVar1 + 0x38))(piVar1,local_3c);
        }
        else {
          iVar5 = FUN_00708768(*(undefined4 *)PTR_DAT_0078692c,iVar5);
          iVar6 = FUN_00496590(param_2[0x8b],iVar7);
          piVar1 = *(int **)(iVar6 + 8);
          FUN_004055e8(&local_38,*(undefined4 *)(iVar5 + 4),
                       *(undefined4 *)
                        (*(int *)(*(int *)(*(int *)PTR_DAT_00787630 + 4) + iVar8 * 4) + 0x148));
          (**(code **)(*piVar1 + 0x38))(piVar1,local_38);
        }
        iVar7 = iVar7 + 1;
      }
LAB_00684bc7:
      iVar8 = iVar8 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,param_2,0);
  puVar2 = local_30;
  *in_FS_OFFSET = uStack_44;
  *in_FS_OFFSET = local_38;
  local_30 = &LAB_00684c17;
  local_34 = (undefined1 *)0x684c0f;
  FUN_00496850(param_2[0x8b],local_38,puVar2);
  return;
}

