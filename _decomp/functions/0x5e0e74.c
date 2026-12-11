// rea decompile_all
// name: FUN_005e0e74
// address: 0x5e0e74
// body: available
// range: 0x5e0e74-0x5e0fe1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e0e89 (push 0x5e0fe2 followed by fs-segment stack chaining); handler 0x5e0fe2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e0e74(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_005e0fe2;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar3 = FUN_0040559c(*(undefined4 *)(param_1[0x51] + 0x10));
  if (iVar3 < 1) {
    if ((((param_1[0x2a] != 0) && (iVar3 = *(int *)(param_1[0x2a] + 0xd8), iVar3 != 0)) &&
        (*(char *)(param_1[0x4f] + 0x2c) != *(char *)(iVar3 + 0x2d))) &&
       (cVar2 = (**(code **)(*param_1 + 100))(), cVar2 != '\0')) {
      FUN_005afdf8(param_1);
    }
    iVar3 = param_1[0x4f];
    FUN_00405374(&local_8,*(undefined4 *)(iVar3 + 0x18));
    uVar4 = FUN_005995a4(*(undefined4 *)(iVar3 + 0x10),0x50);
    cVar2 = FUN_0059a348(param_1[0x31],local_8);
    if (((cVar2 == '\0') || (uVar4 != *(ushort *)(param_1 + 0x37))) &&
       (cVar2 = (**(code **)(*param_1 + 100))(), cVar2 != '\0')) {
      FUN_005afdf8(param_1);
    }
    FUN_0059a348(*(undefined4 *)(param_1[0x4f] + 8),s_HTTPS_005e0ffc);
  }
  else {
    cVar2 = FUN_0059a348(param_1[0x31],*(undefined4 *)(param_1[0x51] + 0x10));
    if (((cVar2 == '\0') || ((uint)*(ushort *)(param_1 + 0x37) != *(uint *)(param_1[0x51] + 0xc)))
       && (cVar2 = (**(code **)(*param_1 + 100))(), cVar2 != '\0')) {
      FUN_005afdf8(param_1);
    }
    iVar3 = param_1[0x51];
    FUN_00405374(&local_8,*(undefined4 *)(iVar3 + 0x10));
    uVar4 = *(uint *)(iVar3 + 0xc);
    FUN_0059a348(*(undefined4 *)(param_1[0x4f] + 8),s_HTTPS_005e0ffc);
  }
  (**(code **)(*param_1 + 0x90))(param_1,local_8);
  (**(code **)(*param_1 + 0x94))(param_1,uVar4);
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_005e0fe9;
  puStack_1c = (undefined1 *)0x5e0fe1;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

