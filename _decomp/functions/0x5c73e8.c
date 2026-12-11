// rea decompile_all
// name: FUN_005c73e8
// address: 0x5c73e8
// body: available
// range: 0x5c73e8-0x5c749b inclusive
// range: 0x5c74bd-0x5c74d8 inclusive
// range: 0x5c74ff-0x5c7505 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7425 (push 0x5c74f8 followed by fs-segment stack chaining); handler 0x5c74f8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c743d (push 0x5c74d9 followed by fs-segment stack chaining); handler 0x5c74d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7477 (push 0x5c749c followed by fs-segment stack chaining); handler 0x5c749c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c73e8(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  
  if ((param_2 == 0) || (param_2 == param_1)) {
    return;
  }
  puStack_24 = (undefined1 *)0x5c7417;
  iVar2 = FUN_005c755c(param_2,0);
  puStack_28 = &LAB_005c74f8;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x5c7432;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005c755c(param_1,1);
  puStack_34 = &LAB_005c74d9;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar6 = *(int *)(iVar2 + 8);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar6 + -1) {
    iVar7 = 0;
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puStack_3c = (undefined1 *)0x5c7458;
      uVar3 = FUN_005c5e68(iVar2,iVar7);
      puStack_3c = (undefined1 *)0x5c7461;
      iVar4 = FUN_004042f0(uVar3);
      puStack_3c = (undefined1 *)0x5c7469;
      piVar5 = (int *)(**(code **)(iVar4 + 0x1c))(iVar4,1,param_1);
      puStack_40 = &LAB_005c749c;
      uStack_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_44;
      puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*piVar5 + 8))(piVar5,uVar3);
      FUN_00428b94(*(undefined4 *)(param_1 + 0x1c),piVar5);
      *in_FS_OFFSET = uStack_44;
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005c74e0;
  puStack_34 = (undefined1 *)0x5c74d8;
  FUN_005c7580(param_1,1,puVar1);
  return;
}

