// rea decompile_all
// name: FUN_005a0638
// address: 0x5a0638
// body: available
// range: 0x5a0638-0x5a06b0 inclusive
// range: 0x5a06fb-0x5a0752 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0657 (push 0x5a0753 followed by fs-segment stack chaining); handler 0x5a0753 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a069a (push 0x5a06b1 followed by fs-segment stack chaining); handler 0x5a06b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a0638(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  puStack_30 = &LAB_005a0753;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_34;
  uStack_38 = 0;
  uStack_3c = 0x5a0664;
  local_8 = param_2;
  uStack_3c = FUN_0040579c(param_2);
  puStack_40 = (undefined4 *)0x5a066e;
  local_c = (**(code **)PTR_DAT_007868a4)();
  if (local_c == 0) {
    puStack_44 = &LAB_005a06b1;
    uStack_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_48;
    puStack_40 = (undefined4 *)((int)register0x00000010 + -4);
    iVar3 = FUN_00599554(local_8);
    puVar1 = puStack_40;
    *in_FS_OFFSET = uStack_48;
    if ((iVar3 < 0) || (0xffff < iVar3)) {
      local_14 = local_8;
      local_10 = 0xb;
      puStack_40 = &local_14;
      puStack_44 = (undefined1 *)0x0;
      uStack_48 = 0x5a0724;
      FUN_004077e0(PTR_PTR_00787048,&local_1c,puVar1);
      uStack_48 = 0x5a0733;
      FUN_0041251c(PTR_PTR_0059f168,1,local_1c);
      uStack_48 = 0x5a0738;
      FUN_00404c50();
    }
  }
  else {
    puStack_40 = (undefined4 *)CONCAT22((short)((uint)local_c >> 0x10),*(undefined2 *)(local_c + 8))
    ;
    puStack_44 = (undefined1 *)0x5a0688;
    (**(code **)PTR_DAT_00786b00)();
  }
  puVar2 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_005a075a;
  uStack_38 = 0x5a0752;
  FUN_00405300(&local_1c,2,puVar2);
  return;
}

