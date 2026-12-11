// rea decompile_all
// name: FUN_00647c7c
// address: 0x647c7c
// body: available
// range: 0x647c7c-0x647d35 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x647c9a (push 0x647d36 followed by fs-segment stack chaining); handler 0x647d36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00647c7c(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_00647d36;
  puStack_38 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_38;
  (**(code **)(*param_1 + 0x1c))();
  FUN_00407410();
  iVar4 = local_8 + -1;
  uVar5 = iVar4 == 0;
  if (-1 < iVar4) {
    do {
      uVar2 = FUN_004059e8(&local_c);
      uVar3 = FUN_00407300(&local_10);
      FUN_0041f9a4(&local_20,iVar4,0xfc,uVar3,uVar2);
      (**(code **)(*param_1 + 0x28))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x24))();
      FUN_00407410();
      FUN_00405cb0(local_c,param_2);
      if ((bool)uVar5) break;
      iVar4 = iVar4 + -1;
      uVar5 = iVar4 == -1;
    } while (!(bool)uVar5);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = param_1;
  puStack_38 = &LAB_00647d3d;
  FUN_0041b448(&local_20,param_1,puVar1);
  FUN_00407300(&local_10);
  FUN_004059e8(&local_c);
  return;
}

