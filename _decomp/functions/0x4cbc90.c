// rea decompile_all
// name: FUN_004cbc90
// address: 0x4cbc90
// body: available
// range: 0x4cbc90-0x4cbf9b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4cbcb0 (push 0x4cbf9c followed by fs-segment stack chaining); handler 0x4cbf9c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cbc90(int *param_1,int param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 extraout_EDX;
  uint uVar10;
  uint uVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_1800 [1514];
  undefined4 uVar13;
  tagRECT *ptVar14;
  LONG *pLVar15;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_2c;
  undefined4 local_28;
  LONG local_24;
  int local_20 [3];
  tagRECT local_14;
  
  bVar12 = 0;
  puStack_3c = (undefined1 *)(local_20 + 7);
  local_2c = 0;
  local_28 = 0;
  puStack_40 = &LAB_004cbf9c;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  piVar2 = local_20 + 7;
  if (param_2 == 0) {
    param_2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x86] + 0x4c));
    piVar2 = (int *)puStack_3c;
  }
  puStack_3c = (undefined1 *)piVar2;
  (**(code **)(**(int **)(param_2 + 0xc) + 8))(*(int **)(param_2 + 0xc),param_1[0x1a]);
  FUN_00436648(*(undefined4 *)(param_2 + 0x14),1);
  FUN_004cb7b4(param_1,&local_14);
  if (*(char *)((int)param_1 + 0x24f) == '\x01') {
    uVar13 = *(undefined4 *)(param_2 + 0xc);
    bVar3 = FUN_00436020(uVar13);
    FUN_0043602c(uVar13,bVar3 | DAT_004cbfac);
    uVar13 = *(undefined4 *)(param_2 + 0xc);
    iVar5 = FUN_00435fe4(uVar13);
    FUN_00436000(uVar13,iVar5 + 2);
    uVar11 = 0x50;
  }
  else {
    uVar11 = 0x45;
    if (*(char *)((int)param_1 + 0x209) != '\0') {
      uVar11 = 0x55;
    }
  }
  cVar4 = FUN_0045a80c(param_1);
  if (cVar4 != '\0') {
    uVar11 = uVar11 | 0x20000;
  }
  ptVar14 = &local_14;
  iVar5 = param_1[0x86];
  uVar10 = uVar11;
  iVar6 = FUN_004cbb90(param_1);
  uVar7 = (uint)(iVar6 != 0);
  uVar13 = 0;
  cVar4 = (**(code **)(*param_1 + 0x50))();
  if (cVar4 == '\0') {
    cVar4 = FUN_0056e41c(param_1[0x86],0);
    if (cVar4 != '\0') goto LAB_004cbd82;
    uVar8 = 0;
  }
  else {
LAB_004cbd82:
    uVar8 = 1;
  }
  FUN_0045a1b0(param_1,&local_28);
  uVar9 = FUN_0040579c(local_28);
  FUN_00511c04(param_2,uVar9,uVar8,uVar13,uVar7,iVar5,uVar10,ptVar14);
  if (*(char *)((int)param_1 + 0x24f) == '\x01') {
    bVar3 = FUN_00436020(*(undefined4 *)(param_2 + 0xc));
    uVar10 = ~CONCAT31((int3)((uint)extraout_EDX >> 8),DAT_004cbfac);
    FUN_0043602c(*(undefined4 *)(param_2 + 0xc),CONCAT31((int3)(uVar10 >> 8),(byte)uVar10 & bVar3));
    iVar5 = FUN_00435fe4(*(undefined4 *)(param_2 + 0xc));
    FUN_00436000(*(undefined4 *)(param_2 + 0xc),iVar5 + -2);
    if (param_1[0x96] != 0) {
      local_24 = local_14.left;
      local_20[(uint)bVar12 * -2] = local_20[(uint)bVar12 * -2 + 4];
      local_20[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
           local_20[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5];
      (local_20 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
           (local_20 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1];
      local_20[0] = local_14.bottom + 6;
      local_20[2] = param_1[0x13] - param_1[0x94];
      pLVar15 = &local_24;
      iVar5 = param_1[0x86];
      iVar6 = FUN_004cbb90(param_1);
      uVar10 = (uint)(iVar6 != 0);
      uVar13 = 0;
      cVar4 = (**(code **)(*param_1 + 0x50))();
      if (cVar4 == '\0') {
        cVar4 = FUN_0056e41c(param_1[0x86],0);
        if (cVar4 != '\0') goto LAB_004cbe44;
        uVar8 = 0;
      }
      else {
LAB_004cbe44:
        uVar8 = 1;
      }
      uVar9 = FUN_0040579c(param_1[0x96]);
      FUN_00511c04(param_2,uVar9,uVar8,uVar13,uVar10,iVar5,uVar11,pLVar15);
    }
  }
  cVar4 = FUN_004045b4(param_1);
  if (cVar4 != '\0') {
    iVar5 = FUN_0056d940(param_1[0x86]);
    if (iVar5 != 0) {
      iVar5 = FUN_0056d940(param_1[0x86]);
      if (*(char *)(*(int *)(iVar5 + 0xbc) + 4) == '\0') goto LAB_004cbf81;
    }
    cVar4 = (**(code **)(*param_1 + 0x50))();
    if (cVar4 != '\0') {
      FUN_0045a1b0(param_1,&local_2c);
      if ((local_2c != 0) && (*(char *)((int)param_1 + 0x24d) != '\0')) {
        cVar4 = FUN_0056e41c(param_1[0x86],0);
        if (cVar4 != '\0') {
          iVar5 = FUN_0056d940(param_1[0x86]);
          if (iVar5 == 0) {
            InflateRect(&local_14,param_1[0x88] + 1,param_1[0x88]);
            if (local_14.top < 3) {
              local_14.top = 3;
            }
            if (param_1[0x13] + -3 < local_14.bottom) {
              local_14.bottom = param_1[0x13] + -3;
            }
            iVar5 = FUN_0056d940(param_1[0x86]);
            iVar5 = FUN_0043da8c(1,*(undefined4 *)
                                    (*(int *)(iVar5 + 0x7894) + 8 +
                                    *(int *)(param_1[0x86] + 0x34) * 300));
            uVar13 = 0x1fffffff;
            iVar6 = FUN_0056d940(param_1[0x86]);
            FUN_00517188(param_2,&local_14,
                         *(undefined4 *)
                          (*(int *)(iVar6 + 0x7894) + *(int *)(param_1[0x86] + 0x34) * 300 + 0x10 +
                          iVar5 * 0x38),uVar13);
          }
        }
      }
    }
  }
LAB_004cbf81:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_004cbfa3;
  puStack_40 = (undefined1 *)0x4cbf9b;
  FUN_00405300(&local_2c,2,puVar1);
  return;
}

