// rea decompile_all
// name: FUN_00709284
// address: 0x709284
// body: available
// range: 0x709284-0x709400 inclusive
// range: 0x70940b-0x709554 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7092ac (push 0x70958b followed by fs-segment stack chaining); handler 0x70958b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7092be (push 0x709566 followed by fs-segment stack chaining); handler 0x709566 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7092db (push 0x709555 followed by fs-segment stack chaining); handler 0x709555 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7092fa (push 0x709401 followed by fs-segment stack chaining); handler 0x709401 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00709284(int param_1)

{
  int iVar1;
  bool bVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 fVar7;
  float10 in_ST4;
  float10 in_ST5;
  float10 fVar8;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar9;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  double local_1c;
  int *local_14;
  int local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_44 = &LAB_0070958b;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_9 = '\0';
  puStack_50 = &LAB_00709566;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_58 = (undefined1 *)0x7092cd;
  local_8 = param_1;
  local_14 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_5c = &LAB_00709555;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_64 = (undefined1 *)0x7092ec;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = FUN_00406858(*(undefined4 *)(local_8 + 0xa0));
  puStack_68 = &LAB_00709401;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_64 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_14 + 0x44))();
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    iVar6 = local_10;
    do {
      fVar7 = in_ST3;
      fVar8 = in_ST5;
      fVar9 = in_ST7;
      if ((*(char *)(*(int *)(local_8 + 0xa0) + 0x18 + iVar5 * 0x68) == '\0') &&
         (*(char *)(*(int *)(local_8 + 0xa0) + 0x19 + iVar5 * 0x68) == '\x02')) {
        cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOHarvest_007095a0);
        if (cVar4 == '\0') {
          FUN_0040d0a8(iVar5,&local_24);
          (**(code **)(*local_14 + 0x38))(local_14,local_24);
          local_9 = '\x01';
          fVar7 = in_ST3;
          fVar8 = in_ST5;
          fVar9 = in_ST7;
        }
        else {
          iVar1 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
          (**(code **)(iVar1 + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOHarvestEdt_007095b8,iVar1,
                     *(undefined4 *)(*(int *)(local_8 + 0xa0) + 0x50 + iVar5 * 0x68),
                     *(undefined4 *)(*(int *)(local_8 + 0xa0) + 0x54 + iVar5 * 0x68));
          FUN_004ad748();
          local_1c = (double)in_ST0;
          in_ST0 = in_ST2;
          in_ST2 = in_ST4;
          in_ST4 = in_ST6;
          in_ST6 = in_ST7;
          FUN_006cee98(PTR_DAT_006cc754);
          bVar2 = (float10)local_1c <= in_ST1;
          in_ST1 = in_ST3;
          fVar7 = in_ST5;
          fVar8 = in_ST7;
          fVar9 = in_ST6;
          if (bVar2) {
            FUN_0040d0a8(iVar5,&local_20);
            (**(code **)(*local_14 + 0x38))(local_14,local_20);
            local_9 = '\x01';
            in_ST1 = in_ST3;
            fVar7 = in_ST5;
            fVar8 = in_ST7;
          }
        }
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
      in_ST3 = fVar7;
      in_ST5 = fVar8;
      in_ST7 = fVar9;
    } while (iVar6 != 0);
  }
  iVar6 = (**(code **)(*local_14 + 0x14))();
  if (0 < iVar6) {
    FUN_0042a4a4(local_14,&local_28);
    FUN_006fddb0(local_8,local_28);
  }
  puVar3 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    iVar6 = local_10;
    do {
      if ((*(char *)(*(int *)(local_8 + 0xa0) + 0x18 + iVar5 * 0x68) != '\0') &&
         (*(char *)(*(int *)(local_8 + 0xa0) + 0x19 + iVar5 * 0x68) == '\x02')) {
        puStack_64 = (undefined1 *)0x709441;
        FUN_0072c88c(local_8,*(int *)(local_8 + 0xa0),puVar3);
        local_9 = '\x01';
        break;
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puStack_64 = (undefined1 *)0x709453;
  (**(code **)(*local_14 + 0x44))();
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    iVar6 = local_10;
    do {
      if ((*(char *)(*(int *)(local_8 + 0xa0) + 0x18 + iVar5 * 0x68) == '\0') &&
         (*(char *)(*(int *)(local_8 + 0xa0) + 0x19 + iVar5 * 0x68) == '\x03')) {
        puStack_64 = (undefined1 *)0x70948b;
        FUN_0040d0a8(iVar5,&local_2c);
        puStack_64 = (undefined1 *)0x709496;
        (**(code **)(*local_14 + 0x38))(local_14,local_2c);
        local_9 = '\x01';
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  if (local_9 != '\0') {
    puStack_64 = (undefined1 *)0x7094ac;
    FUN_006ff420(local_8);
    puStack_64 = (undefined1 *)0x7094b4;
    FUN_00707dac(local_8);
    puStack_64 = (undefined1 *)0x7094bc;
    FUN_00708348(local_8);
  }
  puStack_64 = (undefined1 *)0x7094c4;
  iVar6 = (**(code **)(*local_14 + 0x14))();
  if (0 < iVar6) {
    puStack_64 = (undefined1 *)0x7094d3;
    FUN_0042a4a4(local_14,&local_30);
    puStack_64 = (undefined1 *)0x7094de;
    FUN_006fe654(local_8,local_30);
  }
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    iVar6 = local_10;
    do {
      if (((*(char *)(*(int *)(local_8 + 0xa0) + 0x18 + iVar5 * 0x68) != '\0') &&
          ((&DAT_0078dc1c)[*(int *)(*(int *)(local_8 + 0xa0) + iVar5 * 0x68)] == '\0')) &&
         (*(char *)(*(int *)(local_8 + 0xa0) + 0x19 + iVar5 * 0x68) == '\x03')) {
        puStack_64 = (undefined1 *)0x709537;
        FUN_0072c9ec(local_8,*(undefined4 *)(*(int *)(local_8 + 0xa0) + iVar5 * 0x68));
        local_9 = '\x01';
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puVar3 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_0070955c;
  puStack_5c = (undefined1 *)0x709554;
  FUN_004043ac(local_14,uStack_60,puVar3);
  return;
}

