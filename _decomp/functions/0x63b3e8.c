// rea decompile_all
// name: FUN_0063b3e8
// address: 0x63b3e8
// body: available
// range: 0x63b3e8-0x63b48c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63b408 (push 0x63b4aa followed by fs-segment stack chaining); handler 0x63b4aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63b428 (push 0x63b48d followed by fs-segment stack chaining); handler 0x63b48d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063b3e8(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  short local_14;
  short local_12;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x63b3fd;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_24 = &LAB_0063b4aa;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x63b41a;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)(**(code **)(**(int **)(param_1 + 0x34) + 0x214))
                             (*(int **)(param_1 + 0x34),param_1,0);
  puStack_30 = &LAB_0063b48d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = (**(code **)*local_c)();
  if (7 < iVar2) {
    (**(code **)(*local_c + 0xc))(local_c,&local_14,8);
    if (((local_14 != 1) || (local_12 != 0x100)) || (iVar2 + -8 != local_10)) {
      FUN_0042bae8(local_c);
    }
  }
  (**(code **)(*local_8 + 0xc))(local_8,local_c);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0063b494;
  puStack_30 = (undefined1 *)0x63b48c;
  FUN_004043ac(local_c,uStack_34,puVar1);
  return;
}

