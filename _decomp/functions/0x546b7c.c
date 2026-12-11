// rea decompile_all
// name: FUN_00546b7c
// address: 0x546b7c
// body: available
// range: 0x546b7c-0x546c21 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x546b97 (push 0x546c22 followed by fs-segment stack chaining); handler 0x546c22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00546b7c(int param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_00546c22;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar2 = (uint)*(byte *)(param_1 + 0x39);
  uVar4 = *(undefined4 *)(param_1 + 0x8c);
  uVar7 = *(undefined4 *)(param_1 + 0x88);
  uVar6 = *(undefined4 *)(param_1 + 0x54);
  FUN_004055e8(&local_c,*(undefined4 *)(param_1 + 8),&DAT_00546c3c,uVar6,uVar7,uVar4,uVar2);
  local_8 = FUN_0046f160(*(undefined4 *)(param_1 + 0x30),
                         CONCAT22(extraout_var,*(undefined2 *)(param_1 + 0x60)),
                         *(undefined1 *)(param_1 + 0x38),local_c,uVar6,uVar7,uVar4,uVar2);
  FUN_0046c660(local_8,*(undefined4 *)(param_1 + 0x40));
  iVar3 = FUN_0046c608(param_1);
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      FUN_0046c618(param_1,iVar5);
      uVar4 = FUN_00546b7c();
      FUN_0046c984(local_8,uVar4);
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00546c29;
  puStack_20 = (undefined1 *)0x546c21;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

