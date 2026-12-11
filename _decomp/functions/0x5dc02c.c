// rea decompile_all
// name: FUN_005dc02c
// address: 0x5dc02c
// body: available
// range: 0x5dc02c-0x5dc086 inclusive
// range: 0x5dc0b2-0x5dc246 inclusive
// range: 0x5dc2b1-0x5dc2cc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc049 (push 0x5dc2cd followed by fs-segment stack chaining); handler 0x5dc2cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc061 (push 0x5dc087 followed by fs-segment stack chaining); handler 0x5dc087 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc0bd (push 0x5dc2aa followed by fs-segment stack chaining); handler 0x5dc2aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc108 (push 0x5dc28d followed by fs-segment stack chaining); handler 0x5dc28d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc195 (push 0x5dc26a followed by fs-segment stack chaining); handler 0x5dc26a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc1ee (push 0x5dc247 followed by fs-segment stack chaining); handler 0x5dc247 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dc02c(int param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 **ppuVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puStack_70;
  undefined4 *puStack_6c;
  undefined4 **ppuStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int local_24;
  undefined4 *local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 *local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  puStack_3c = &LAB_005dc2cd;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = 0;
  local_c = (undefined4 *)0x0;
  puStack_48 = &LAB_005dc087;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x5dc070;
  local_c = (undefined4 *)FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_50 = (undefined1 *)0x5dc07d;
  FUN_0042c2fc(local_c,param_2);
  puVar3 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_48 = &LAB_005dc2aa;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x5dc0c7;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_50 = (undefined1 *)(**(code **)*local_c)(local_c,(undefined4 *)*local_c,puVar3);
  puStack_54 = (undefined1 *)local_c[1];
  uStack_58 = 0x5dc0d8;
  local_10 = (undefined1 *)(**(code **)PTR_DAT_007869c8)();
  if (local_10 == (undefined1 *)0x0) {
    puStack_50 = (undefined1 *)0x5dc0f3;
    FUN_005d98bc(0xb0,7);
    puStack_50 = (undefined1 *)0x5dc0f8;
    FUN_00404cfc();
  }
  else {
    puStack_54 = &LAB_005dc28d;
    uStack_58 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_58;
    puStack_5c = (undefined1 *)0x81;
    puStack_60 = (undefined1 *)0x5dc123;
    puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00406a34(&local_24,PTR_DAT_005dc004,1);
    *(undefined1 *)(local_24 + 0x80) = 0;
    if (*(int *)(param_1 + 0x6c) != 0) {
      puStack_5c = *(undefined1 **)(param_1 + 0x70);
      puStack_60 = (undefined1 *)0x0;
      uStack_64 = 0x80;
      ppuStack_68 = (undefined4 **)local_24;
      puStack_6c = (undefined4 *)0x5dc14e;
      (**(code **)(param_1 + 0x6c))();
    }
    puStack_5c = (undefined1 *)0x0;
    puStack_60 = local_10;
    uStack_64 = 0x5dc160;
    local_1c = (**(code **)PTR_DAT_007876c4)();
    if (local_1c == 0) {
      puStack_5c = (undefined1 *)0x5dc17b;
      FUN_005d98bc(0xb0,0x23);
      puStack_5c = (undefined1 *)0x5dc180;
      FUN_00404cfc();
      puStack_50 = (undefined1 *)0x5dc185;
      FUN_00404cfc();
    }
    else {
      puStack_60 = &LAB_005dc26a;
      uStack_64 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_64;
      local_20 = (undefined4 *)0x0;
      ppuStack_68 = &local_20;
      puStack_6c = &local_18;
      puStack_70 = &local_14;
      puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
      iVar4 = (**(code **)PTR_DAT_00786c30)();
      if (iVar4 == 1) {
        puStack_6c = (undefined4 *)&LAB_005dc247;
        puStack_70 = (undefined4 *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStack_70;
        ppuStack_68 = (undefined4 **)((int)register0x00000010 + -4);
        local_8 = (**(code **)PTR_DAT_007870f0)();
        ppuVar2 = ppuStack_68;
        puVar1 = puStack_70;
        *in_FS_OFFSET = puStack_70;
        ppuStack_68 = (undefined4 **)&LAB_005dc24e;
        puStack_6c = *(undefined4 **)PTR_DAT_00786c80;
        puStack_70 = local_20;
        (**(code **)PTR_DAT_00786c58)(*(code **)PTR_DAT_00786c58,puVar1,ppuVar2);
        puStack_6c = (undefined4 *)local_18;
        puStack_70 = (undefined4 *)0x5dc237;
        (**(code **)PTR_DAT_00786c80)();
        puStack_6c = (undefined4 *)local_14;
        puStack_70 = (undefined4 *)0x5dc245;
        (**(code **)PTR_DAT_00786ac0)();
        return;
      }
      ppuStack_68 = (undefined4 **)0x5dc1cf;
      FUN_005d98bc(0xad,0x23);
      ppuStack_68 = (undefined4 **)0x5dc1d4;
      FUN_00404cfc();
      puStack_5c = (undefined1 *)0x5dc1d9;
      FUN_00404cfc();
      puStack_50 = (undefined1 *)0x5dc1de;
      FUN_00404cfc();
    }
  }
  puVar3 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_005dc2d4;
  puStack_3c = (undefined1 *)0x5dc2cc;
  FUN_00406b60(&local_24,PTR_DAT_005dc004,puVar3);
  return;
}

