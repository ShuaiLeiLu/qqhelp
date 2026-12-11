// rea decompile_all
// name: FUN_0064d5e0
// address: 0x64d5e0
// body: available
// range: 0x64d5e0-0x64d67a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64d5fb (push 0x64d67b followed by fs-segment stack chaining); handler 0x64d67b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064d5e0(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  puStack_20 = &LAB_0064d67b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  if ((*(int *)(*(int *)(param_1 + 0x1d8) + 4) != 0) &&
     (iVar6 = *(int *)(*(int *)(*(int *)(param_1 + 0x1d8) + 0x24) + 8),
     puStack_1c = (undefined1 *)((int)register0x00000010 + -4), -1 < iVar6 + -1)) {
    iVar5 = 0;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    do {
      local_8 = FUN_00428d5c(*(undefined4 *)(*(int *)(param_1 + 0x1d8) + 0x24),iVar5);
      uVar2 = FUN_00428d5c(*(undefined4 *)(*(int *)(param_1 + 0x1d8) + 0x24),iVar5);
      uVar3 = FUN_00652098(param_1);
      FUN_00405b74(&local_c,*(undefined4 *)(local_8 + 0x38));
      piVar4 = (int *)FUN_0064a15c(uVar3,local_c);
      (**(code **)(*piVar4 + 8))(piVar4,uVar2);
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0064d682;
  puStack_20 = (undefined1 *)0x64d67a;
  FUN_004059e8(&local_c,uStack_24,puVar1);
  return;
}

