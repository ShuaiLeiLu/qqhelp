// rea decompile_all
// name: FUN_004310cc
// address: 0x4310cc
// body: available
// range: 0x4310cc-0x431188 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4310e1 (push 0x431189 followed by fs-segment stack chaining); handler 0x431189 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004310cc(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (int *)0x0;
  local_10 = 0;
  puStack_1c = &LAB_00431189;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_004254cc(*(undefined4 *)(in_stack_00000004 + -0x10),*(undefined4 *)(in_stack_00000004 + -8),
               &local_8);
  if (local_8 == 0) {
    FUN_004309e4();
    FUN_00431a48(*(undefined4 *)(in_stack_00000004 + -4),0xd,in_stack_00000004);
  }
  else {
    uVar3 = FUN_00407300(&local_c);
    cVar2 = FUN_00414350(local_8,&DAT_00431198,uVar3);
    if (cVar2 != '\0') {
      uVar3 = (**(code **)(*local_c + 0xc))();
      FUN_00430d98(uVar3,&local_10);
      FUN_004309e4();
      FUN_00430024(*(undefined4 *)(in_stack_00000004 + -4),local_10,in_stack_00000004);
    }
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00431190;
  puStack_1c = (undefined1 *)0x431178;
  FUN_004052dc(&local_10,uStack_20,puVar1);
  puStack_1c = (undefined1 *)0x431180;
  FUN_00407300(&local_c);
  puStack_1c = (undefined1 *)0x431188;
  FUN_00407300(&local_8);
  return;
}

