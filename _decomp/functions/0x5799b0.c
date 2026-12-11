// rea decompile_all
// name: FUN_005799b0
// address: 0x5799b0
// body: available
// range: 0x5799b0-0x579aa4 inclusive
// range: 0x579aee-0x579af7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5799db (push 0x579ae7 followed by fs-segment stack chaining); handler 0x579ae7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x579a43 (push 0x579aa5 followed by fs-segment stack chaining); handler 0x579aa5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_005799b0(int param_1,int *param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x5799d0;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 4));
  puStack_24 = &LAB_00579ae7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  if ((param_3 != '\0') &&
     (iVar6 = *(int *)(*(int *)(param_1 + 0x18) + 8),
     puStack_20 = (undefined1 *)((int)register0x00000010 + -4), -1 < iVar6 + -1)) {
    iVar7 = 0;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puStack_2c = (undefined1 *)0x579a00;
      iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x18),iVar7);
      if (iVar3 != 0) {
        puStack_2c = (undefined1 *)0x579a11;
        uVar4 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x18),iVar7);
        puStack_2c = (undefined1 *)0x579a1b;
        cVar2 = (**(code **)(*param_2 + 4))(param_2,uVar4);
        if (cVar2 != '\0') {
          puStack_2c = (undefined1 *)0x579a24;
          uVar5 = FUN_00404cfc();
          goto LAB_00579aee;
        }
      }
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puStack_2c = (undefined1 *)0x579a38;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 8));
  puStack_30 = &LAB_00579aa5;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00579bbc(param_1);
  if ((param_3 != '\0') && (iVar6 = *(int *)(*(int *)(param_1 + 0x40) + 8), -1 < iVar6 + -1)) {
    iVar7 = 0;
    do {
      uVar4 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x40),iVar7);
      cVar2 = FUN_0057a7b8(uVar4,param_2);
      if (cVar2 != '\0') {
        FUN_00404cfc();
        puStack_2c = (undefined1 *)0x579a86;
        uVar5 = FUN_00404cfc();
LAB_00579aee:
        return uVar5 & 0xffffff00;
      }
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00579aac;
  puStack_30 = (undefined1 *)0x579aa4;
  uVar5 = FUN_004ae1e8(*(undefined4 *)(param_1 + 8),uStack_34,puVar1);
  return uVar5;
}

