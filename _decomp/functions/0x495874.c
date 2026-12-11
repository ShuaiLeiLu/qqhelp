// rea decompile_all
// name: FUN_00495874
// address: 0x495874
// body: available
// range: 0x495874-0x49594e inclusive
// range: 0x495956-0x49595c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4958ab (push 0x49594f followed by fs-segment stack chaining); handler 0x49594f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00495874(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)0x49588b;
  local_8 = param_1;
  FUN_00495838(param_1);
  puStack_38 = (undefined1 *)0x495890;
  cVar2 = FUN_00460e20();
  if (cVar2 == '\0') {
    return;
  }
  puStack_38 = (undefined1 *)0x4958a0;
  (**(code **)(*local_8 + 0x20))();
  puStack_3c = &LAB_0049594f;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00429bc8(local_8);
  iVar3 = iVar3 + -1;
  if (-1 < iVar3) {
    do {
      FUN_00495838(local_8);
      uVar4 = FUN_00460b1c();
      FUN_0043e5b4(uVar4,iVar3);
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  iVar3 = FUN_00429bc8(local_8);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      local_28 = 3;
      local_24 = 0;
      iVar5 = FUN_00495824(local_8,iVar6);
      local_20 = *(undefined4 *)(iVar5 + 0x24);
      FUN_00495838(local_8);
      uVar4 = FUN_00460b1c();
      FUN_0043e5a4(uVar4,iVar6,&local_28);
      iVar5 = FUN_00495824(local_8,iVar6);
      *(int *)(iVar5 + 0x28) = iVar6;
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_00495838(local_8);
  FUN_00499f9c();
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = (undefined1 *)0x495956;
  puStack_3c = (undefined1 *)0x49594e;
  (**(code **)(*local_8 + 0x24))(local_8,*local_8,puVar1);
  return;
}

