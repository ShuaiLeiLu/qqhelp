// rea decompile_all
// name: FUN_004f1904
// address: 0x4f1904
// body: available
// range: 0x4f1904-0x4f19a8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f192a (push 0x4f19a9 followed by fs-segment stack chaining); handler 0x4f19a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f1904(int param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_14 = *param_2;
  uStack_10 = param_2[1];
  uStack_c = param_2[2];
  uStack_8 = param_2[3];
  puStack_2c = &LAB_004f19a9;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uVar2 = FUN_0045c4bc(*(undefined4 *)(param_1 + 4),param_3);
  uVar2 = uVar2 & 0xffffffdf;
  iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c));
  (**(code **)(**(int **)(iVar3 + 0xc) + 8))
            (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)(param_1 + 4) + 0x68));
  puVar9 = &local_14;
  uVar8 = *(undefined4 *)(param_1 + 0x1c);
  iVar3 = FUN_004f1848(param_1);
  uVar4 = (uint)(iVar3 != 0);
  uVar7 = 0;
  FUN_004f1598(param_1,&local_18);
  uVar5 = FUN_0040579c(local_18);
  uVar6 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c));
  FUN_00511c04(uVar6,uVar5,1,uVar7,uVar4,uVar8,uVar2,puVar9);
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004f19b0;
  puStack_2c = (undefined1 *)0x4f19a8;
  FUN_004052dc(&local_18,uStack_30,puVar1);
  return;
}

