// rea decompile_all
// name: FUN_005e1d20
// address: 0x5e1d20
// body: available
// range: 0x5e1d20-0x5e1f56 inclusive
// range: 0x5e1f6f-0x5e201e inclusive
// range: 0x5e20bb-0x5e20d5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1d45 (push 0x5e20d6 followed by fs-segment stack chaining); handler 0x5e20d6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1e06 (push 0x5e20b4 followed by fs-segment stack chaining); handler 0x5e20b4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1ea3 (push 0x5e201f followed by fs-segment stack chaining); handler 0x5e201f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1f0c (push 0x5e1f57 followed by fs-segment stack chaining); handler 0x5e1f57 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e1d20(int param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_3c;
  undefined4 local_38;
  char *local_34;
  undefined *local_30;
  int *local_2c;
  int local_28;
  char local_21;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  local_3c = 0;
  local_38 = 0;
  puStack_50 = &LAB_005e20d6;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_5c = (undefined1 *)0x5e1d4e;
  local_10 = param_2;
  local_c = param_3;
  local_8 = param_1;
  cVar2 = FUN_005e1628();
  puVar1 = puStack_4c;
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_54;
    puStack_4c = &LAB_005e20dd;
    puStack_50 = (undefined1 *)0x5e20d5;
    FUN_00405300(&local_3c,2,puVar1);
    return;
  }
  local_20 = 0;
  local_28 = 0;
  if (*(int *)(local_c + 0xb8) != 0) {
    puStack_58 = (undefined1 *)0x5e1d75;
    cVar2 = FUN_005e0364(local_c);
    if (cVar2 == '\0') {
      puStack_58 = (undefined1 *)0x5e1d96;
      FUN_005e357c(local_8);
      puStack_58 = (undefined1 *)0x5e1d9b;
      cVar2 = FUN_005e03e8();
      if ((cVar2 != '\0') && ((*(byte *)(local_8 + 0x13a) & 2) == 0)) {
        local_20 = 2;
      }
    }
    else if ((*(byte *)(local_8 + 0x139) & 0x10) == 0) {
      local_20 = 1;
    }
  }
  local_18 = *(undefined4 *)(local_c + 0xb8);
  if (local_20 == 0) {
LAB_005e1dd6:
    local_21 = '\0';
  }
  else {
    puStack_58 = (undefined1 *)0x5e1dd2;
    cVar2 = FUN_00404544(local_18,PTR_PTR_004269b8);
    if (cVar2 != '\0') goto LAB_005e1dd6;
    local_21 = '\x01';
  }
  if (local_21 == '\0') {
    local_1c = 0;
  }
  else {
    puStack_58 = (undefined1 *)0x5e1df1;
    local_1c = FUN_0040437c(PTR_PTR_00426a34,1);
  }
  puStack_5c = &LAB_005e20b4;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  if (local_21 != '\0') {
    *(undefined4 *)(local_c + 0xb8) = local_1c;
  }
  local_2c = *(int **)(local_8 + 0x114);
  if (*(int *)(local_c + 0xb8) == 0) {
    local_14 = 0;
    puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
    if (local_2c != (int *)0x0) {
      puStack_64 = (undefined1 *)0x5e1e41;
      puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
      cVar2 = (**(code **)(*local_2c + 0x34))();
      if (cVar2 != '\0') {
        puStack_64 = (undefined1 *)0x0;
        local_34 = s_deflate_005e20ec;
        local_30 = &DAT_005e20fc;
        puStack_68 = (undefined1 *)0x5e1e6a;
        local_28 = FUN_0059766c(*(undefined4 *)(local_c + 0x1c),&local_34,1);
        local_28 = local_28 + 1;
      }
    }
    if (local_28 < 1) {
      local_14 = *(int *)(local_c + 0xb8);
    }
    else {
      puStack_64 = (undefined1 *)0x5e1e80;
      local_14 = FUN_0040437c(PTR_PTR_00426a34,1);
    }
  }
  puStack_68 = &LAB_005e201f;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_70 = (undefined1 *)0x5e1eb7;
  puStack_64 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040c860(*(undefined4 *)(local_c + 0x80),&local_38);
  puStack_70 = (undefined1 *)0x5e1ec9;
  iVar3 = (**(code **)PTR_DAT_0078665c)(s_chunked_005e210c,local_38);
  if (iVar3 < 1) {
    if (*(char *)(local_c + 0x7c) == '\0') {
      puStack_70 = (undefined1 *)0x5e1f7f;
      cVar2 = FUN_005beb34(*(undefined4 *)(local_c + 0x4c),s_multipart_005e211c);
      if (cVar2 == '\0') {
        if (local_14 == 0) {
          puStack_70 = (undefined1 *)0x5e1fbc;
          FUN_005a9668(*(undefined4 *)(local_8 + 0x90));
        }
        else {
          puStack_70 = (undefined1 *)0xffffffff;
          puStack_74 = (undefined1 *)0xffffffff;
          uStack_78 = 0x5e1fac;
          (**(code **)(**(int **)(local_8 + 0x90) + 0xbc))(*(int **)(local_8 + 0x90),local_14,1);
        }
      }
      else {
        puStack_74 = (undefined1 *)0x5e1f89;
        puStack_70 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005e1aa0();
      }
    }
    else {
      if (*(int *)(local_c + 0x2c) == 0) {
        if (*(int *)(local_c + 0x28) == 0) goto LAB_005e1fbc;
      }
      else if (*(int *)(local_c + 0x2c) < 1) goto LAB_005e1fbc;
      puStack_74 = &LAB_005e1f57;
      uStack_78 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_78;
      if (local_14 == 0) {
        puStack_70 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005a9578(*(undefined4 *)(local_8 + 0x90));
      }
      else {
        puStack_70 = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(**(int **)(local_8 + 0x90) + 0xbc))
                  (*(int **)(local_8 + 0x90),local_14,0,*(undefined4 *)(local_c + 0x28),
                   *(undefined4 *)(local_c + 0x2c));
      }
      *in_FS_OFFSET = uStack_78;
    }
  }
  else {
    puStack_74 = (undefined1 *)0x5e1ed3;
    puStack_70 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005e18ac();
  }
LAB_005e1fbc:
  if (0 < local_28) {
    puStack_70 = (undefined1 *)0x0;
    puStack_74 = (undefined1 *)0x0;
    uStack_78 = 0x5e1fce;
    FUN_0042bae8(local_14);
    if (local_28 == 1) {
      puStack_70 = (undefined1 *)0x5e1fed;
      (**(code **)(*local_2c + 0x48))(local_2c,local_14,*(undefined4 *)(local_c + 0xb8));
    }
    else if (local_28 == 2) {
      puStack_70 = (undefined1 *)0x5e2003;
      (**(code **)(*local_2c + 0x54))(local_2c,local_14,*(undefined4 *)(local_c + 0xb8));
    }
  }
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_005e2026;
  if (0 < local_28) {
    puStack_68 = (undefined1 *)0x5e201e;
    FUN_00414340(&local_14,uStack_6c,puVar1);
  }
  return;
}

