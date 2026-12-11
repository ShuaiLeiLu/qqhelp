// rea decompile_all
// name: FUN_004683c4
// address: 0x4683c4
// body: available
// range: 0x4683c4-0x468482 inclusive
// range: 0x4684a7-0x4684b0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46842b (push 0x4684a0 followed by fs-segment stack chaining); handler 0x4684a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x468452 (push 0x468483 followed by fs-segment stack chaining); handler 0x468483 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_004683c4(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (param_2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x4683dc;
    iVar3 = FUN_00467978(param_1);
    puStack_20 = (undefined1 *)0x4683e5;
    iVar4 = FUN_00467978(param_2);
    if (iVar3 == iVar4) {
      puStack_20 = (undefined1 *)0x4683f9;
      iVar3 = FUN_00467978(param_1);
      if (iVar3 == 0) {
        puStack_20 = (undefined1 *)0x468404;
        iVar3 = FUN_00467978(param_2);
        if (iVar3 == 0) {
          return 1;
        }
      }
      puStack_20 = (undefined1 *)0x46841d;
      uVar5 = FUN_0040437c(PTR_PTR_00426a34,1);
      puStack_24 = &LAB_004684a0;
      uStack_28 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_28;
      puStack_2c = (undefined1 *)0x468438;
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*param_1 + 0x3c))(param_1,uVar5);
      puStack_2c = (undefined1 *)0x468444;
      uVar6 = FUN_0040437c(PTR_PTR_00426a34,1);
      puStack_30 = &LAB_00468483;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*param_2 + 0x3c))(param_2,uVar6);
      FUN_00468380(uVar5,uVar6);
      puVar1 = puStack_2c;
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_0046848a;
      puStack_30 = (undefined1 *)0x468482;
      uVar2 = FUN_004043ac(uVar6,uStack_34,puVar1);
      return uVar2;
    }
  }
  return 0;
}

