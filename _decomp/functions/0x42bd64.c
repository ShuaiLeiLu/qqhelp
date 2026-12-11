// rea decompile_all
// name: FUN_0042bd64
// address: 0x42bd64
// body: available
// range: 0x42bd64-0x42be3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42bdd9 (push 0x42be40 followed by fs-segment stack chaining); handler 0x42be40 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042bd64(undefined4 param_1,undefined4 *param_2,undefined4 param_3,uint param_4,int param_5
                 )

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int extraout_EDX;
  uint uVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  uint local_18;
  undefined1 local_14 [16];
  
  if ((param_5 == 0) && (param_4 == 0)) {
    puStack_2c = (undefined1 *)0x0;
    puStack_30 = (undefined1 *)0x0;
    uStack_34 = 0x42bd89;
    FUN_0042bae8(param_2);
    puStack_2c = (undefined1 *)0x42bd8f;
    param_4 = (**(code **)*param_2)();
    param_5 = extraout_EDX;
  }
  if (param_5 == 0) {
    if (param_4 < 0xf001) {
LAB_0042bdbd:
      local_18 = param_4;
      goto LAB_0042bdc3;
    }
  }
  else if (param_5 < 1) goto LAB_0042bdbd;
  local_18 = 0xf000;
LAB_0042bdc3:
  puStack_2c = (undefined1 *)0x42bdcb;
  uVar2 = FUN_00402ee0(local_18);
  puStack_30 = &LAB_0042be40;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = local_14 + 0x10;
  do {
    puVar1 = puStack_2c;
    if ((param_5 == 0) && (param_4 == 0)) {
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_0042be47;
      puStack_30 = (undefined1 *)0x42be3f;
      FUN_00402f10(uVar2,local_18,puVar1);
      return;
    }
    if ((int)local_18 >> 0x1f == param_5) {
      if (param_4 <= local_18) goto LAB_0042bdf5;
LAB_0042bdf0:
      uVar3 = local_18;
    }
    else {
      if ((int)local_18 >> 0x1f < param_5) goto LAB_0042bdf0;
LAB_0042bdf5:
      uVar3 = param_4;
    }
    FUN_0042bcf4(param_2,uVar2,uVar3);
    FUN_0042bd2c(param_1,uVar2,uVar3);
    bVar4 = param_4 < uVar3;
    param_4 = param_4 - uVar3;
    param_5 = (param_5 - ((int)uVar3 >> 0x1f)) - (uint)bVar4;
  } while( true );
}

