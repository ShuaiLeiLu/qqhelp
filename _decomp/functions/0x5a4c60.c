// rea decompile_all
// name: FUN_005a4c60
// address: 0x5a4c60
// body: available
// range: 0x5a4c60-0x5a4dad inclusive
// range: 0x5a4dd9-0x5a4df3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a4c81 (push 0x5a4df4 followed by fs-segment stack chaining); handler 0x5a4df4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a4d83 (push 0x5a4dae followed by fs-segment stack chaining); handler 0x5a4dae lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a4c60(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  uint *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  uint local_14;
  undefined1 local_10;
  uint local_c;
  undefined1 local_8 [4];
  
  puStack_30 = local_8 + 4;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_34 = &LAB_005a4df4;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (uint *)0x5a4ca9;
  puStack_3c = (uint *)FUN_00597b68(*(char *)(param_1 + 0x36) == '\x01',
                                    *(undefined4 *)PTR_DAT_00786b44,*(undefined4 *)PTR_DAT_00787684)
  ;
  puStack_40 = (undefined1 *)0x5a4cbb;
  FUN_005a4c0c(param_1,0xffff,4);
  uVar3 = CONCAT22(extraout_var,*(short *)(param_1 + 0x20));
  if (((*(short *)(param_1 + 0x20) == 0) && (*(short *)(param_1 + 0xc) != 0)) &&
     (*(short *)(param_1 + 0xe) != 0)) {
    if (*(ushort *)(param_1 + 0xe) < *(ushort *)(param_1 + 0xc)) {
      local_14 = (uint)*(ushort *)(param_1 + 0xc);
      local_10 = 0;
      local_c = (uint)*(ushort *)(param_1 + 0xe);
      local_8[0] = 0;
      puStack_3c = &local_14;
      puStack_40 = (undefined1 *)0x1;
      uStack_44 = 0x5a4d11;
      FUN_004077e0(PTR_PTR_0078710c,&local_18);
      uStack_44 = 0x5a4d20;
      FUN_0041251c(PTR_PTR_00594d74,1,local_18);
      uStack_44 = 0x5a4d25;
      FUN_00404c50();
    }
    else {
      puStack_3c = (uint *)0x5a4d31;
      cVar2 = FUN_005a51cc(param_1);
      if (cVar2 == '\0') {
        local_14 = (uint)*(ushort *)(param_1 + 0xc);
        local_10 = 0;
        local_c = (uint)*(ushort *)(param_1 + 0xe);
        local_8[0] = 0;
        puStack_3c = &local_14;
        puStack_40 = (undefined1 *)0x1;
        uStack_44 = 0x5a4d62;
        FUN_004077e0(PTR_PTR_00787254,&local_1c);
        uStack_44 = 0x5a4d71;
        FUN_0041251c(PTR_PTR_00594d08,1,local_1c);
        uStack_44 = 0x5a4d76;
        FUN_00404c50();
      }
    }
  }
  else {
    puStack_40 = &LAB_005a4dae;
    uStack_44 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_44;
    puStack_3c = (uint *)(local_8 + 4);
    (**(code **)(**(int **)PTR_DAT_007874fc + 0xc))
              (*(int **)PTR_DAT_007874fc,*(undefined4 *)(param_1 + 0x10),
               *(undefined4 *)(param_1 + 0x18),
               CONCAT31((int3)((uint)uVar3 >> 8),*(undefined1 *)(param_1 + 0x2d)),uVar3);
    FUN_005a50f4(param_1);
    *in_FS_OFFSET = uStack_44;
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005a4dfb;
  puStack_34 = (undefined1 *)0x5a4df3;
  FUN_00405300(&local_20,3,puVar1);
  return;
}

