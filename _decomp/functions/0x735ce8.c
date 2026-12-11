// rea decompile_all
// name: FUN_00735ce8
// address: 0x735ce8
// body: available
// range: 0x735ce8-0x736007 inclusive
// range: 0x736012-0x73601a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x735d06 (push 0x736008 followed by fs-segment stack chaining); handler 0x736008 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00735ce8(int param_1)

{
  int iVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_8;
  
  puVar2 = PTR_DAT_00786530;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  puStack_1c = &LAB_00736008;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (**(int **)(param_1 + 0x5a4) == 0) {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_006d28f8(PTR_DAT_006cc754,s_MPTowerParse_NOGuard_00736024,0);
    *in_FS_OFFSET = uStack_20;
  }
  else if (*(int *)(param_1 + 0x35c) < 1) {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_006d28f8(PTR_DAT_006cc754,s_MPTowerParse_NODigTime_00736044,0);
    *in_FS_OFFSET = uStack_20;
  }
  else {
    puVar3 = (undefined1 *)((int)register0x00000010 + -4);
    if (*(char *)(param_1 + 0x34c) != '\0') {
      cVar4 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                        (*(int **)(*(int *)puVar2 + 4),u_OnlyBoss_00736060);
      puVar3 = puStack_18;
      if (cVar4 != '\0') {
        FUN_00736074(param_1);
        uStack_8 = 0x1000000;
        *in_FS_OFFSET = uStack_20;
        goto LAB_00736012;
      }
    }
    puStack_18 = puVar3;
    if (((*(char *)(param_1 + 0x34c) == '\0') || (*(int *)(param_1 + 0x350) < 3)) ||
       (*(int *)(param_1 + 0x354) < 3)) {
      iVar5 = 0x24;
      do {
        iVar1 = *(int *)(param_1 + 0x358 + iVar5 * 0x10);
        if (((iVar1 == 2) || (iVar1 == 4)) && (*(int *)(param_1 + 0x354 + iVar5 * 0x10) == 1)) {
          cVar4 = FUN_00733410(param_1,iVar5);
          if (cVar4 != '\0') {
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(int *)(param_1 + 0x35c) < 1) {
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(char *)(param_1 + 0x34c) != '\0') {
            cVar4 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                              (*(int **)(*(int *)puVar2 + 4),u_OnlyBoss_00736060);
            if (cVar4 != '\0') {
              FUN_00736074(param_1);
              uStack_8 = 0x1000000;
              *in_FS_OFFSET = uStack_20;
              goto LAB_00736012;
            }
          }
          if (((*(char *)(param_1 + 0x34c) != '\0') && (2 < *(int *)(param_1 + 0x350))) &&
             (2 < *(int *)(param_1 + 0x354))) {
            FUN_00736074(param_1);
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      iVar5 = 0x24;
      do {
        if (*(char *)(param_1 + 0x35c + iVar5 * 0x10) != '\0') {
          cVar4 = FUN_00733410(param_1,iVar5);
          if (cVar4 != '\0') {
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(int *)(param_1 + 0x35c) < 1) {
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(char *)(param_1 + 0x34c) != '\0') {
            cVar4 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                              (*(int **)(*(int *)puVar2 + 4),u_OnlyBoss_00736060);
            if (cVar4 != '\0') {
              FUN_00736074(param_1);
              uStack_8 = 0x1000000;
              *in_FS_OFFSET = uStack_20;
              goto LAB_00736012;
            }
          }
          if (((*(char *)(param_1 + 0x34c) != '\0') && (2 < *(int *)(param_1 + 0x350))) &&
             (2 < *(int *)(param_1 + 0x354))) {
            FUN_00736074(param_1);
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      iVar5 = 1;
      do {
        if (*(char *)(param_1 + 0x35c + iVar5 * 0x10) != '\0') {
          cVar4 = FUN_00733410(param_1,iVar5);
          if (cVar4 != '\0') {
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(int *)(param_1 + 0x35c) < 1) {
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
          if (*(char *)(param_1 + 0x34c) != '\0') {
            cVar4 = (**(code **)(**(int **)(*(int *)puVar2 + 4) + 0x2c))
                              (*(int **)(*(int *)puVar2 + 4),u_OnlyBoss_00736060);
            if (cVar4 != '\0') {
              FUN_00736074(param_1);
              uStack_8 = 0x1000000;
              *in_FS_OFFSET = uStack_20;
              goto LAB_00736012;
            }
          }
          if (((*(char *)(param_1 + 0x34c) != '\0') && (2 < *(int *)(param_1 + 0x350))) &&
             (2 < *(int *)(param_1 + 0x354))) {
            FUN_00736074(param_1);
            uStack_8 = 0x1000000;
            *in_FS_OFFSET = uStack_20;
            goto LAB_00736012;
          }
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != 0x25);
      *in_FS_OFFSET = uStack_20;
    }
    else {
      FUN_00736074(param_1);
      uStack_8 = 0x1000000;
      *in_FS_OFFSET = uStack_20;
    }
  }
LAB_00736012:
  return uStack_8 >> 0x18;
}

