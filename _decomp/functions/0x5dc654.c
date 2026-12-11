// rea decompile_all
// name: FUN_005dc654
// address: 0x5dc654
// body: available
// range: 0x5dc654-0x5dc71f inclusive
// range: 0x5dc727-0x5dc730 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dc699 (push 0x5dc720 followed by fs-segment stack chaining); handler 0x5dc720 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005dc654(int param_1,undefined4 param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined *puStack_20;
  
  puStack_20 = &DAT_005dc734;
  puStack_24 = (undefined1 *)0x5dc674;
  puStack_24 = (undefined1 *)FUN_0040579c(param_2);
  uStack_28 = 0x5dc67e;
  iVar2 = (**(code **)PTR_DAT_0078724c)();
  if (iVar2 != 0) {
    puStack_24 = &LAB_005dc720;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    if (param_3 == 1) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      iVar3 = FUN_005d9890(iVar2,0,*(undefined4 *)(param_1 + 0x6c),*(undefined4 *)(param_1 + 0x70));
      if (iVar3 != 0) {
        FUN_005d9824(param_1,iVar3);
        (**(code **)PTR_DAT_00786f1c)();
        puVar1 = puStack_20;
        uVar4 = uStack_28;
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined *)0x5dc727;
        uStack_28 = 0x5dc71e;
        puStack_24 = (undefined1 *)iVar2;
        uVar4 = (**(code **)PTR_DAT_00786578)(*(code **)PTR_DAT_00786578,uVar4,puVar1);
        return uVar4;
      }
      FUN_005d98bc(0xd5,5);
      FUN_00404cfc();
    }
    else {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_005d98bc(0xd5,0x7c);
      FUN_00404cfc();
    }
  }
  return 0;
}

