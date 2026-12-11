// rea decompile_all
// name: FUN_0067985c
// address: 0x67985c
// body: available
// range: 0x67985c-0x679c16 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679883 (push 0x679c4d followed by fs-segment stack chaining); handler 0x679c4d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x679891 (push 0x679c28 followed by fs-segment stack chaining); handler 0x679c28 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6798b3 (push 0x679c17 followed by fs-segment stack chaining); handler 0x679c17 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0067985c(int param_1)

{
  undefined4 *puVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar9;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar10;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_c;
  undefined1 local_8 [4];
  
  puVar2 = PTR_DAT_0078692c;
  local_20 = local_8 + 4;
  local_2c = local_8 + 4;
  iVar8 = 5;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_00679c4d;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_00679c28;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6798a8;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x4bc) + 0x22c));
  puStack_3c = &LAB_00679c17;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = local_8 + 4;
  (**(code **)(**(int **)(param_1 + 0x4bc) + 0xd8))();
  local_c = 0;
  iVar8 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 0x13c));
  if (-1 < iVar8 + -1) {
    iVar9 = 0;
    do {
      puVar1 = *(undefined4 **)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8);
      if (((((*(char *)((int)puVar1 + 0x7d) == '\0') && (*(char *)(puVar1 + 0x55) == '\0')) &&
           (bVar10 = puVar1[0x19] == 0, (int)puVar1[0x19] < 1)) &&
          ((FUN_004056e8(puVar1[0x52],&DAT_00679c64), !bVar10 &&
           (cVar4 = FUN_0074179c(*(undefined4 *)puVar2,*puVar1), cVar4 == '\0')))) &&
         (*(char *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x25) == '\0')) {
        FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
        iVar5 = FUN_00496504(*(undefined4 *)(*(int *)(param_1 + 0x4bc) + 0x22c),local_c);
        FUN_00496048(iVar5,*(undefined4 *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8));
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))
                  (*(int **)(iVar5 + 8),
                   *(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x10));
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x14),
                     local_8 + -0x10);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),unaff_ESI);
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)puVar2 + 0x13c) + 4 + iVar9 * 8),
                     local_8 + -0x14);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),unaff_EDI);
        cVar4 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                             **(undefined4 **)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8));
        if (cVar4 == '\0') {
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        else {
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00679c78);
        }
        cVar4 = FUN_006c29c4(*(undefined4 *)PTR_DAT_00787630,
                             **(undefined4 **)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8));
        if ((cVar4 == '\0') &&
           (*(char *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x27) == '\0')) {
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
        }
        else {
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00679c78);
        }
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x58),
                     &local_20);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_20);
        FUN_0040f848(&DAT_00679c88,&local_24);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_24);
        if (*(int *)(*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x134) < 1) {
          FUN_004055e8(&local_30,&DAT_00679c94,
                       *(undefined4 *)
                        (*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x148));
          (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_30);
        }
        else {
          iVar6 = FUN_00708768(*(undefined4 *)puVar2,
                               *(undefined4 *)
                                (*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x134));
          if (iVar6 == 0) {
            FUN_004055e8(&local_2c,&DAT_00679c94,
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x148));
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_2c);
          }
          else {
            FUN_004055e8(&local_28,*(undefined4 *)(iVar6 + 4),
                         *(undefined4 *)
                          (*(int *)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8) + 0x148));
            (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),local_28);
          }
        }
        iVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseSeed_00679ca0);
        if (extraout_EDX == 0) {
          if (iVar6 != 0) {
LAB_00679b85:
            iVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FuseSeed_00679ca0);
            iVar6 = **(int **)(*(int *)(*(int *)puVar2 + 0x13c) + iVar9 * 8);
            if (iVar6 >> 0x1f == extraout_EDX_00 && iVar6 == iVar7) {
              FUN_00556a24(*(undefined4 *)(param_1 + 0x4bc),local_c);
              FUN_00495f98(iVar5,&DAT_00679c78);
            }
          }
        }
        else if (0 < extraout_EDX) goto LAB_00679b85;
        local_c = local_c + 1;
      }
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x4bc),0);
  puVar3 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00679c1e;
  puStack_3c = (undefined1 *)0x679c16;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x4bc) + 0x22c),uStack_40,puVar3);
  return;
}

