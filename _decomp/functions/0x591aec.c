// rea decompile_all
// name: FUN_00591aec
// address: 0x591aec
// body: available
// range: 0x591aec-0x591e4a inclusive
// range: 0x591e52-0x591e84 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x591b29 (push 0x591e85 followed by fs-segment stack chaining); handler 0x591e85 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x591bab (push 0x591e4b followed by fs-segment stack chaining); handler 0x591e4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00591aec(undefined4 param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  undefined **ppuVar5;
  undefined **ppuVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined1 uVar8;
  char **ppcVar9;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  int local_48;
  int *local_44;
  undefined4 local_40;
  char *local_3c;
  char local_35;
  char *local_34;
  char *local_30;
  undefined2 local_2a;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined1 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  uStack_60 = (undefined1 *)((int)register0x00000010 + -4);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_3c = (char *)0x0;
  local_40 = 0;
  for (; -1 < param_5; param_5 = param_5 + -1) {
  }
  local_8 = (undefined1 *)((int)register0x00000010 + -0x5c);
  puStack_64 = &LAB_00591e85;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  puStack_6c = (undefined1 *)0x591b34;
  local_10 = param_2;
  local_c = param_1;
  FUN_004052dc(param_4);
  puStack_6c = (undefined1 *)0x591b3c;
  local_28 = FUN_0040559c(local_c);
  if (local_28 != 0) {
    bVar7 = false;
    *local_10 = 0;
    puStack_6c = (undefined1 *)0x591b59;
    local_30 = (char *)FUN_0040579c(local_c);
    if (-1 < local_28 + -1) {
      local_48 = local_28;
      bVar7 = false;
      do {
        if (*local_30 == '&') {
          bVar7 = true;
        }
        local_30 = local_30 + 1;
        local_48 = local_48 + -1;
      } while (local_48 != 0);
    }
    if (bVar7) {
      puStack_6c = (undefined1 *)0x591b9d;
      local_44 = (int *)FUN_0058508c(PTR_PTR_00584ee8,1,local_28);
      puStack_70 = &LAB_00591e4b;
      uStack_74 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_74;
      puStack_6c = (undefined1 *)((int)register0x00000010 + -4);
      local_30 = (char *)FUN_0040579c(local_c);
      local_14 = 0;
      if (local_28 < 1) {
LAB_00591e1d:
        uVar4 = FUN_0042bac8(local_44);
        FUN_004053cc(param_4,local_44[1],uVar4);
        puVar3 = puStack_6c;
        *in_FS_OFFSET = uStack_74;
        puStack_6c = (undefined1 *)0x591e52;
        puStack_70 = (undefined1 *)0x591e4a;
        FUN_004043ac(local_44,uStack_74,puVar3);
        return;
      }
LAB_00591bca:
      local_35 = '\0';
      if (*local_30 == '&') {
        local_34 = local_30 + 1;
        iVar1 = local_14 + 1;
        if (iVar1 <= local_28 + -1) {
          local_48 = ((local_28 + -1) - iVar1) + 1;
          local_18 = iVar1;
          do {
            if (*local_34 == '&') {
              local_35 = '\0';
              break;
            }
            if (*local_34 == ';') {
              FUN_004057fc(local_c,local_14 + 1,(local_18 - local_14) + 1,&local_3c);
              iVar1 = FUN_0040559c(local_3c);
              local_30 = local_30 + iVar1 + -1;
              iVar1 = FUN_0040559c(local_3c);
              local_14 = local_14 + iVar1 + -1;
              bVar7 = local_14 == 0;
              local_1c = 5;
              ppuVar5 = &PTR_s__amp__0077f1fc;
              ppuVar6 = &PTR_DAT_0077f1e8;
              goto LAB_00591c57;
            }
            local_34 = local_34 + 1;
            local_18 = local_18 + 1;
            local_48 = local_48 + -1;
          } while (local_48 != 0);
        }
      }
      goto LAB_00591df5;
    }
    puStack_6c = (undefined1 *)0x591b89;
    FUN_00405330(param_4,local_c);
  }
  puVar3 = uStack_60;
  *in_FS_OFFSET = uStack_68;
  uStack_60 = &LAB_00591e8c;
  puStack_64 = (undefined1 *)0x591e67;
  FUN_004052dc(&local_54,uStack_68,puVar3);
  puStack_64 = (undefined1 *)0x591e6f;
  FUN_004059e8(&local_50);
  puStack_64 = (undefined1 *)0x591e77;
  FUN_004052dc(&local_4c);
  puStack_64 = (undefined1 *)0x591e84;
  FUN_00405300(&local_40,2);
  return;
  while( true ) {
    ppuVar6 = ppuVar6 + 1;
    ppuVar5 = ppuVar5 + 1;
    local_1c = local_1c + -1;
    bVar7 = false;
    if (local_1c == 0) break;
LAB_00591c57:
    FUN_004056e8(local_3c,*ppuVar5);
    if (bVar7) {
      FUN_00405374(&local_40,*ppuVar6);
      uVar4 = FUN_0040559c(local_40);
      uVar2 = thunk_FUN_004057a8(&local_40);
      (**(code **)(*local_44 + 0x10))(local_44,uVar2,uVar4);
      local_35 = '\x01';
      break;
    }
  }
  uVar8 = local_35 == '\0';
  if ((bool)uVar8) {
    FUN_004057fc(local_3c,1,2,&local_4c);
    FUN_004056e8(local_4c,&DAT_00591ea0);
    if ((bool)uVar8) {
      ppcVar9 = &local_3c;
      iVar1 = FUN_0040559c(local_3c);
      FUN_004057fc(local_3c,3,iVar1 + -3,ppcVar9);
      iVar1 = FUN_0040559c(local_3c);
      if (0 < iVar1) {
        if ((*local_3c == 'x') || (*local_3c == 'X')) {
          puVar3 = (undefined1 *)thunk_FUN_004057a8(&local_3c);
          *puVar3 = 0x24;
        }
        local_20 = FUN_00403ca0(local_3c,&local_24);
        if (((-1 < local_20) && (local_20 < 0x10000)) && (local_24 == 0)) {
          local_2a = (undefined2)local_20;
          FUN_00405af8(&local_50,CONCAT22(extraout_var,(undefined2)local_20));
          FUN_0059139c(local_50,&local_40);
          uVar4 = FUN_0040559c(local_40);
          uVar2 = thunk_FUN_004057a8(&local_40);
          (**(code **)(*local_44 + 0x10))(local_44,uVar2,uVar4);
          local_35 = '\x01';
          goto LAB_00591df5;
        }
      }
    }
  }
  if (local_35 == '\0') {
    puVar3 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005919ec(local_3c,&local_54);
    FUN_00405374(&local_40,local_54,puVar3);
    iVar1 = FUN_0040559c(local_40);
    if (iVar1 == 0) {
      uVar4 = FUN_0040559c(local_3c);
      uVar2 = thunk_FUN_004057a8(&local_3c);
      (**(code **)(*local_44 + 0x10))(local_44,uVar2,uVar4);
    }
    else {
      uVar4 = FUN_0040559c(local_40);
      uVar2 = thunk_FUN_004057a8(&local_40);
      (**(code **)(*local_44 + 0x10))(local_44,uVar2,uVar4);
    }
    local_35 = '\x01';
    *local_10 = 1;
  }
LAB_00591df5:
  if (local_35 == '\0') {
    (**(code **)(*local_44 + 0x10))(local_44,local_30,1);
  }
  local_30 = local_30 + 1;
  local_14 = local_14 + 1;
  if (local_28 <= local_14) goto LAB_00591e1d;
  goto LAB_00591bca;
}

