// rea decompile_all
// name: FUN_005a9578
// address: 0x5a9578
// body: available
// range: 0x5a9578-0x5a9658 inclusive
// range: 0x5a9660-0x5a9665 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a95b3 (push 0x5a9659 followed by fs-segment stack chaining); handler 0x5a9659 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a9578(int *param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint uStack_14;
  int iStack_10;
  
  if (param_5 == 0) {
    if (param_4 == 0) {
      return;
    }
  }
  else if (param_5 < 1) {
    return;
  }
  iStack_10 = param_5;
  uStack_14 = param_4;
  puStack_18 = (undefined1 *)0x5a95a8;
  (**(code **)(*param_1 + 0x34))(param_1,0);
  puStack_1c = &LAB_005a9659;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    bVar4 = param_5 < 0;
    if (param_5 == 0) {
      bVar4 = param_4 < 0x7fffffff;
    }
    uVar1 = FUN_00597b68(bVar4,param_4,0x7fffffff);
    uVar2 = FUN_00598624(uVar1,*(undefined4 *)(param_1[0x26] + 0x20));
    if (0 < (int)uVar2) {
      FUN_005a6014(param_1[0x26],uVar2);
      bVar4 = param_4 < uVar2;
      param_4 = param_4 - uVar2;
      param_5 = (param_5 - ((int)uVar2 >> 0x1f)) - (uint)bVar4;
      if (param_5 == 0) {
        if (param_4 == 0) goto LAB_005a9641;
      }
      else if (param_5 < 0) {
LAB_005a9641:
        *in_FS_OFFSET = uStack_20;
        puStack_18 = (undefined1 *)0x5a9660;
        puStack_1c = (undefined1 *)0x5a9658;
        (**(code **)(*param_1 + 0x3c))(param_1,0);
        return;
      }
    }
    iVar3 = FUN_005a8ae8(param_1,0,0xffffffff,1);
    if (iVar3 < 1) {
      (**(code **)(*param_1 + 0x74))(param_1,1,1);
    }
  } while( true );
}

