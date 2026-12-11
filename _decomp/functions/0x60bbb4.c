// rea decompile_all
// name: FUN_0060bbb4
// address: 0x60bbb4
// body: available
// range: 0x60bbb4-0x60bcb7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60bbd5 (push 0x60bcb8 followed by fs-segment stack chaining); handler 0x60bcb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060bbb4(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  byte *pbVar1;
  byte bVar2;
  undefined1 *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int *in_FS_OFFSET;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  byte *local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0060bcb8;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  local_8 = param_3;
  local_9 = FUN_00608c90(param_1,param_2,param_3);
  if (local_9 != '\0') {
    if ((param_4 % 3 == 0) && (param_4 / 3 < 0x101)) {
      uVar5 = param_4 % 3;
      *(int *)(param_1 + 0x14) = param_4 / 3;
      local_10 = *(byte **)(param_1 + 4);
      iVar6 = *(int *)(param_1 + 0x14);
      if (-1 < iVar6 + -1) {
        iVar7 = 0;
        do {
          iVar4 = FUN_00608a28(param_1,uVar5);
          pbVar1 = (byte *)(iVar4 + 0x45 + iVar7 * 4);
          pbVar1[2] = *(byte *)(*(int *)(param_1 + 0xc) + 0x13c + (uint)*local_10);
          pbVar1[1] = *(byte *)(*(int *)(param_1 + 0xc) + 0x13c + (uint)local_10[1]);
          bVar2 = *(byte *)(*(int *)(param_1 + 0xc) + 0x13c + (uint)local_10[2]);
          uVar5 = (uint)bVar2;
          *pbVar1 = bVar2;
          pbVar1[3] = 0;
          local_10 = local_10 + 3;
          iVar7 = iVar7 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
    }
    else {
      local_9 = '\0';
      FUN_004077e0(PTR_PTR_00786d40,&local_14);
      FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_006076a8,local_14);
    }
  }
  puVar3 = puStack_28;
  *in_FS_OFFSET = param_4;
  puStack_28 = &LAB_0060bcbf;
  iStack_2c = 0x60bcb7;
  FUN_004052dc(&local_14,param_4,puVar3);
  return;
}

