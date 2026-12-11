// rea decompile_all
// name: FUN_00668f1c
// address: 0x668f1c
// body: available
// range: 0x668f1c-0x66931d inclusive
// range: 0x669335-0x66934f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x668f3b (push 0x669350 followed by fs-segment stack chaining); handler 0x669350 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x669029 (push 0x66931e followed by fs-segment stack chaining); handler 0x66931e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00668f1c(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 extraout_EDX;
  undefined4 uVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined *puStack_44;
  undefined4 uStack_40;
  undefined *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_00669350;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined *)0x668f46;
  local_8 = param_1;
  iVar4 = FUN_00668b9c(param_1);
  if (iVar4 == 0) {
LAB_00669335:
    puVar2 = puStack_30;
    *in_FS_OFFSET = uStack_38;
    puStack_30 = &LAB_00669357;
    puStack_34 = (undefined1 *)0x66934f;
    FUN_00405300(&local_20,2,puVar2);
    return;
  }
  puStack_3c = (undefined *)0x668f58;
  iVar5 = FUN_00668bc0(local_8);
  if (iVar5 < 0) goto LAB_00669335;
  puStack_3c = (undefined *)0x668f6b;
  iVar6 = FUN_00655710(iVar4,iVar5);
  piVar1 = *(int **)(*(int *)(local_8 + 0x9dc) + 0x23c);
  puStack_3c = (undefined *)0x668f83;
  local_10 = (**(code **)(*piVar1 + 0x18))(piVar1,iVar5);
  puStack_3c = (undefined *)0x668f8f;
  cVar3 = FUN_00655718(iVar4,iVar5);
  if (cVar3 == '\0') {
    puStack_3c = (undefined *)0x668ffb;
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x9f8),&DAT_00669398);
    puStack_3c = (undefined *)0x66900b;
    (**(code **)(**(int **)(local_8 + 0x9f8) + 100))(*(int **)(local_8 + 0x9f8),0);
    *(undefined1 *)(iVar6 + 4) = 0;
  }
  else {
    puStack_3c = (undefined *)0x668f9c;
    local_14 = FUN_006556e8(iVar4,iVar5);
    puStack_3c = &DAT_00669368;
    uStack_40 = 0x668fb0;
    FUN_0040d0a8(local_14 + -1,&local_20);
    uStack_40 = local_20;
    puStack_44 = &DAT_00669384;
    puStack_48 = (undefined1 *)0x668fc5;
    FUN_0040565c(&local_1c,3);
    puStack_48 = (undefined1 *)0x668fd6;
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x9f8),local_1c);
    puStack_48 = (undefined1 *)0x668fe6;
    (**(code **)(**(int **)(local_8 + 0x9f8) + 100))(*(int **)(local_8 + 0x9f8),1);
  }
  puStack_48 = (undefined1 *)0x66901b;
  local_c = FUN_006549a0(PTR_DAT_006542d8,1);
  puStack_4c = &LAB_0066931e;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_006556a4(iVar4,iVar5,local_c);
  if (*(char *)(iVar6 + 4) != '\0') {
    if (*(int *)(local_c + 8) == 1) {
      local_18 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(local_c + 0xc));
      if ((local_18 == 0) ||
         ((*(char *)(local_18 + 0x25) != '\0' &&
          (*(int *)(local_10 + 0x14) < *(int *)(local_18 + 0x18))))) {
        *(undefined1 *)(iVar6 + 4) = 0;
        FUN_006556a4(iVar4,iVar5,local_c);
      }
    }
    else if (*(int *)(local_c + 0x10) == 5) {
      local_18 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(local_c + 0x14));
      if ((local_18 == 0) ||
         ((*(char *)(local_18 + 0x25) != '\0' &&
          (*(int *)(local_10 + 0x14) < *(int *)(local_18 + 0x18))))) {
        *(undefined1 *)(iVar6 + 4) = 0;
        FUN_006556a4(iVar4,iVar5,local_c);
      }
    }
  }
  (**(code **)(**(int **)(local_8 + 0x9f8) + 0xcc))
            (*(int **)(local_8 + 0x9f8),*(undefined1 *)(iVar6 + 4));
  uVar7 = (**(code **)(**(int **)(local_8 + 0x9f8) + 200))();
  piVar1 = *(int **)(local_8 + 0x9f8);
  piVar1[3] = uVar7 & 0x7f;
  (**(code **)(*piVar1 + 0x80))();
  (**(code **)(**(int **)(local_8 + 0x9ec) + 100))
            (*(int **)(local_8 + 0x9ec),
             CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)(iVar6 + 4)) ^ 1);
  (**(code **)(**(int **)(local_8 + 0x9ec) + 0xcc))
            (*(int **)(local_8 + 0x9ec),*(undefined1 *)(local_c + 5));
  (**(code **)(**(int **)(local_8 + 0x9e8) + 0xd0))
            (*(int **)(local_8 + 0x9e8),*(undefined4 *)(local_c + 8));
  iVar4 = (**(code **)(**(int **)(local_8 + 0x9e8) + 0xcc))();
  if (iVar4 == 1) {
    iVar4 = (**(code **)(**(int **)(*(int *)(local_8 + 0x9f4) + 0x23c) + 0x14))();
    if (5 < iVar4) {
      piVar1 = *(int **)(*(int *)(local_8 + 0x9f4) + 0x23c);
      iVar4 = (**(code **)(*piVar1 + 0x14))();
      (**(code **)(*piVar1 + 0x48))(piVar1,iVar4 + -1);
    }
  }
  else {
    iVar4 = (**(code **)(**(int **)(*(int *)(local_8 + 0x9f4) + 0x23c) + 0x14))();
    if (iVar4 == 5) {
      piVar1 = *(int **)(*(int *)(local_8 + 0x9f4) + 0x23c);
      (**(code **)(*piVar1 + 0x38))(piVar1,&LAB_006693c0);
    }
  }
  (**(code **)(**(int **)(local_8 + 0x9f4) + 0xd0))
            (*(int **)(local_8 + 0x9f4),*(undefined4 *)(local_c + 0x10));
  iVar4 = (**(code **)(**(int **)(local_8 + 0x9f4) + 0xcc))();
  if (iVar4 == -1) {
    (**(code **)(**(int **)(local_8 + 0x9f4) + 0xd0))(*(int **)(local_8 + 0x9f4),0);
  }
  if ((*(char *)(local_c + 5) == '\0') || (*(char *)(iVar6 + 4) != '\0')) {
LAB_00669246:
    uVar8 = 0;
  }
  else {
    uVar7 = (**(code **)(**(int **)(local_8 + 0x9e8) + 0xcc))();
    if ((1 < uVar7) && (2 < uVar7 - 7)) goto LAB_00669246;
    uVar8 = 1;
  }
  (**(code **)(**(int **)(local_8 + 0x9e4) + 100))(*(int **)(local_8 + 0x9e4),uVar8);
  if ((*(char *)(iVar6 + 4) == '\0') && (*(char *)(local_c + 5) != '\0')) {
    uVar8 = 1;
  }
  else {
    uVar8 = 0;
  }
  (**(code **)(**(int **)(local_8 + 0x9e8) + 100))(*(int **)(local_8 + 0x9e8),uVar8);
  if (*(char *)(iVar6 + 4) == '\0') {
    cVar3 = (**(code **)(**(int **)(local_8 + 0x9e4) + 0x50))();
    if (cVar3 == '\0') goto LAB_00669295;
    uVar8 = 1;
  }
  else {
LAB_00669295:
    uVar8 = 0;
  }
  (**(code **)(**(int **)(local_8 + 0x9f4) + 100))(*(int **)(local_8 + 0x9f4),uVar8);
  if (*(char *)(iVar6 + 4) == '\0') {
    iVar4 = (**(code **)(**(int **)(local_8 + 0x9e8) + 0xcc))();
    if ((iVar4 == 1) && (*(char *)(local_c + 5) != '\0')) {
LAB_006692f8:
      uVar8 = 1;
      goto LAB_006692fa;
    }
    iVar4 = (**(code **)(**(int **)(local_8 + 0x9f4) + 0xcc))();
    if (iVar4 == 5) {
      cVar3 = (**(code **)(**(int **)(local_8 + 0x9e4) + 0x50))();
      if (cVar3 != '\0') goto LAB_006692f8;
    }
  }
  uVar8 = 0;
LAB_006692fa:
  (**(code **)(**(int **)(local_8 + 0x9f0) + 100))(*(int **)(local_8 + 0x9f0),uVar8);
  puVar2 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &DAT_00669325;
  puStack_4c = (undefined1 *)0x66931d;
  FUN_004043ac(local_c,uStack_50,puVar2);
  return;
}

