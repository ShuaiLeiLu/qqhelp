// rea decompile_all
// name: FUN_006eda1c
// address: 0x6eda1c
// body: available
// range: 0x6eda1c-0x6edc00 inclusive
// range: 0x6ede74-0x6ede8e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eda3d (push 0x6ede8f followed by fs-segment stack chaining); handler 0x6ede8f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eda53 (push 0x6ede6d followed by fs-segment stack chaining); handler 0x6ede6d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6eda61 (push 0x6ede4f followed by fs-segment stack chaining); handler 0x6ede4f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6edb19 (push 0x6edc01 followed by fs-segment stack chaining); handler 0x6edc01 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006eda1c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *local_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined4 local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 6;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_006ede8f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_30 = &LAB_006ede6d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006ede4f;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  if (param_1 == DAT_0078dc08) {
    puStack_44 = (undefined1 *)0x6eda83;
    local_38 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MyHelp_006edea4);
    puVar1 = local_38;
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_40;
      local_38 = (undefined1 *)0x6eda94;
      FUN_00404cfc(0,uStack_40,puVar1);
      goto LAB_006ede74;
    }
  }
  else {
    puStack_44 = (undefined1 *)0x6edaad;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_FriendHelp_006edeb8);
    puVar1 = local_38;
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_40;
      local_38 = (undefined1 *)0x6edabe;
      FUN_00404cfc(0,uStack_40,puVar1);
      goto LAB_006ede74;
    }
  }
  if (param_1 != DAT_0078dc08) {
    puStack_44 = (undefined1 *)0x6edad8;
    cVar2 = FUN_00708860(DAT_0078dc08);
    puVar1 = local_38;
    if (cVar2 != '\0') {
      *in_FS_OFFSET = uStack_40;
      local_38 = (undefined1 *)0x6edae9;
      FUN_00404cfc(0,uStack_40,puVar1);
LAB_006ede74:
      puVar1 = local_20;
      *in_FS_OFFSET = uStack_28;
      local_20 = &LAB_006ede96;
      local_24 = (undefined1 *)0x6ede8e;
      FUN_00405300(&local_38,8,puVar1);
      return;
    }
  }
  puStack_44 = (undefined1 *)0x6edafc;
  iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
  puStack_44 = (undefined1 *)0x6edb0b;
  piVar3 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_48 = &LAB_006edc01;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      if (*(char *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar6 * 0x68) == '\0') {
        for (iVar7 = *(int *)(*(int *)(param_1 + 0xa0) + 0x1c + iVar6 * 0x68); 0 < iVar7;
            iVar7 = iVar7 + -1) {
          FUN_0040d0a8(iVar6,(int)register0x00000010 + -0x1c);
          (**(code **)(*piVar3 + 0x38))(piVar3,unaff_EDI);
          iVar4 = (**(code **)(**(int **)(DAT_0078dc08 + 0x66c) + 0x14))();
          if (3 < iVar4) {
            FUN_0042a4a4(piVar3,&local_20);
            FUN_006ed7bc(param_1,local_20);
            FUN_00404cfc();
            puVar1 = local_38;
            *in_FS_OFFSET = uStack_40;
            local_38 = (undefined1 *)0x6edba1;
            FUN_00404cfc(0,uStack_40,puVar1);
            goto LAB_006ede74;
          }
        }
        *(undefined4 *)(*(int *)(param_1 + 0xa0) + 0x1c + iVar6 * 0x68) = 0;
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  iVar5 = (**(code **)(*piVar3 + 0x14))();
  if (0 < iVar5) {
    FUN_0042a4a4(piVar3,&local_24);
    FUN_006ed7bc(param_1,local_24);
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &DAT_006edc08;
  puStack_48 = (undefined1 *)0x6edc00;
  FUN_004043ac(piVar3,uStack_4c,puVar1);
  return;
}

