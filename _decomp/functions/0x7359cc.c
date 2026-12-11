// rea decompile_all
// name: FUN_007359cc
// address: 0x7359cc
// body: available
// range: 0x7359cc-0x735b0e inclusive
// range: 0x735b19-0x735c39 inclusive
// range: 0x735c44-0x735c59 inclusive
// range: 0x735c64-0x735c79 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7359ee (push 0x735c7a followed by fs-segment stack chaining); handler 0x735c7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7359fc (push 0x735c5a followed by fs-segment stack chaining); handler 0x735c5a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x735a3f (push 0x735b0f followed by fs-segment stack chaining); handler 0x735b0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x735bc4 (push 0x735c3a followed by fs-segment stack chaining); handler 0x735c3a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007359cc(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  uint local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)0x7359e3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_28 = &LAB_00735c7a;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  bVar5 = true;
  puStack_34 = &LAB_00735c5a;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined1 *)0x735a0c;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004056e8(local_c,&DAT_00735c90);
  if (bVar5) {
    puStack_3c = (undefined1 *)0x735a20;
    local_14 = FUN_00406858(*(undefined4 *)(local_8 + 0x5a4));
    if (-1 < local_14 + -1) {
      local_10 = 0;
      do {
        puStack_40 = &LAB_00735b0f;
        uStack_44 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_44;
        puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
        iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTowerCmb_00735c98);
        if (extraout_EDX == 0) {
          if (iVar3 != 0) {
LAB_00735a64:
            uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTowerCmb_00735c98);
            if ((int)local_10 >> 0x1f == extraout_EDX_00) {
              if (uVar4 <= local_10) {
LAB_00735a91:
                *in_FS_OFFSET = uStack_44;
                *in_FS_OFFSET = uStack_38;
                goto LAB_00735c64;
              }
            }
            else if (extraout_EDX_00 <= (int)local_10 >> 0x1f) goto LAB_00735a91;
          }
        }
        else if (0 < extraout_EDX) goto LAB_00735a64;
        if (*(int *)(*(int *)(local_8 + 0x5a4) + local_10 * 4) == 0) {
          iVar3 = FUN_007357e0();
          if (iVar3 < 1) {
            *in_FS_OFFSET = uStack_44;
            *in_FS_OFFSET = uStack_38;
            goto LAB_00735c64;
          }
          cVar2 = FUN_00735770(iVar3);
          if (cVar2 != '\0') {
            FUN_00735340(local_8,iVar3,&DAT_00735cc0);
          }
          FUN_0073501c(local_8,iVar3,&DAT_00735cd0);
        }
        *in_FS_OFFSET = uStack_44;
        local_10 = local_10 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  else {
    puStack_3c = (undefined1 *)0x735b3e;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPNOUP_00735cd8);
    if (cVar2 != '\0') {
      *in_FS_OFFSET = uStack_38;
      goto LAB_00735c64;
    }
    puStack_3c = (undefined1 *)0x735b5d;
    local_14 = FUN_00406858(*(undefined4 *)(local_8 + 0x5a4));
    if (-1 < local_14 + -1) {
      local_10 = 0;
      do {
        iVar3 = *(int *)(*(int *)(local_8 + 0x5a4) + local_10 * 4);
        if (iVar3 != 0) {
          puStack_3c = (undefined1 *)0x735b8f;
          FUN_0073501c(local_8,iVar3,&DAT_00735cc0);
        }
        local_10 = local_10 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
    puStack_3c = (undefined1 *)0x735ba5;
    local_14 = FUN_00406858(*(undefined4 *)(local_8 + 0x5a8));
    if (-1 < local_14 + -1) {
      local_10 = 0;
      do {
        puStack_40 = &LAB_00735c3a;
        uStack_44 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_44;
        puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
        if (*(int *)(*(int *)(local_8 + 0x5a8) + local_10 * 4) == 0) {
          puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
          iVar3 = FUN_0073590c();
          if (iVar3 < 1) {
            *in_FS_OFFSET = uStack_44;
            *in_FS_OFFSET = uStack_38;
            goto LAB_00735c64;
          }
          cVar2 = FUN_00735700(iVar3);
          if (cVar2 != '\0') {
            FUN_0073501c(local_8,iVar3,&DAT_00735cc0);
          }
          cVar2 = FUN_00735770(iVar3);
          if (cVar2 == '\0') {
            FUN_00735340(local_8,iVar3,&DAT_00735cd0);
          }
        }
        *in_FS_OFFSET = uStack_44;
        local_10 = local_10 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  *in_FS_OFFSET = uStack_38;
LAB_00735c64:
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00735c81;
  puStack_28 = (undefined1 *)0x735c79;
  FUN_004052dc(&local_c,uStack_2c,puVar1);
  return;
}

