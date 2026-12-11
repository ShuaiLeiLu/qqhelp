// rea decompile_all
// name: FUN_004c5814
// address: 0x4c5814
// body: available
// range: 0x4c5814-0x4c58a6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c583b (push 0x4c58a7 followed by fs-segment stack chaining); handler 0x4c58a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c5814(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined1 *apuStack_17f0 [1523];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  
  bVar5 = 0;
  apuStack_17f0[0x5f2] = (undefined1 *)(apuStack_17f0 + 0x5fb);
  local_18 = 0;
  local_14 = *param_4;
  uStack_10 = param_4[1];
  uStack_c = param_4[2];
  puStack_8 = (undefined1 *)param_4[3];
  apuStack_17f0[0x5f1] = &LAB_004c58a7;
  apuStack_17f0[0x5f0] = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = apuStack_17f0 + 0x5f0;
  *(undefined4 *)(param_1 + 8) = param_2;
  FUN_00405330(param_1 + 0x18,param_3);
  puVar3 = (undefined4 *)(param_1 + 0x28 + (uint)bVar5 * -8);
  *(undefined4 *)(param_1 + 0x24) = local_14;
  puVar4 = puVar3 + (uint)bVar5 * -2 + 1;
  *puVar3 = apuStack_17f0[(uint)bVar5 * -2 + 0x5f8];
  *puVar4 = apuStack_17f0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
  puVar4[(uint)bVar5 * -2 + 1] =
       (apuStack_17f0 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
  FUN_0040c978(*(undefined4 *)(param_1 + 0x18),&local_18);
  FUN_00405330(param_1 + 0x1c,local_18);
  uVar2 = FUN_0040559c(*(undefined4 *)(param_1 + 0x1c));
  puVar1 = apuStack_17f0[0x5f2];
  *(undefined4 *)(param_1 + 0x14) = uVar2;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x24);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 0x28);
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
  *in_FS_OFFSET = apuStack_17f0[0x5f0];
  apuStack_17f0[0x5f2] = &LAB_004c58ae;
  apuStack_17f0[0x5f1] = (undefined1 *)0x4c58a6;
  FUN_004052dc(&local_18,apuStack_17f0[0x5f0],puVar1);
  return;
}

