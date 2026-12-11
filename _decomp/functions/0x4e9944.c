// rea decompile_all
// name: FUN_004e9944
// address: 0x4e9944
// body: available
// range: 0x4e9944-0x4e9a79 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e9965 (push 0x4e9a7a followed by fs-segment stack chaining); handler 0x4e9a7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e9944(int param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined4 *puVar11;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [16];
  undefined4 local_8;
  
  puStack_30 = local_18 + 0x14;
  local_20 = 0;
  local_1c = 0;
  local_8 = 0;
  puStack_34 = &LAB_004e9a7a;
  puStack_38 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_38;
  iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
  FUN_00407b64(0,0,*(int *)(param_1 + 0x1c) + 4,local_18,*(undefined4 *)(param_1 + 0x20));
  FUN_004d5f98(param_1);
  iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  bVar1 = FUN_00436020(*(undefined4 *)(iVar2 + 0xc));
  uVar3 = (uint)(bVar1 | DAT_004e9a8c);
  iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  FUN_0043602c(*(undefined4 *)(iVar2 + 0xc),uVar3);
  FUN_00405374(&local_8,*(undefined4 *)(param_1 + 8));
  FUN_0055ae18(local_8,&DAT_004e9a98,0,&local_1c);
  FUN_00405374(&local_8,local_1c);
  puVar11 = &local_20;
  FUN_0055ae18(local_8,&LAB_004e9aa4,0);
  FUN_00405374(&local_8,local_20);
  iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
  puVar10 = local_18;
  uVar9 = 0x150;
  uVar8 = *(undefined4 *)(param_1 + 0x6c);
  uVar7 = 0;
  uVar6 = 0;
  uVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  uVar5 = FUN_0040579c(local_8);
  FUN_00511c04(uVar4,uVar5,1,uVar6,uVar7,uVar8,uVar9,puVar10);
  puVar10 = puStack_38;
  *in_FS_OFFSET = (int)puVar11;
  puStack_38 = &LAB_004e9a81;
  FUN_00405300(&local_20,2,puVar10);
  FUN_004052dc(&local_8);
  return;
}

