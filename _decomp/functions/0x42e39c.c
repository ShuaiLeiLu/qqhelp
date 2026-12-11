// rea decompile_all
// name: FUN_0042e39c
// address: 0x42e39c
// body: available
// range: 0x42e39c-0x42e44d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e3ae (push 0x42e44e followed by fs-segment stack chaining); handler 0x42e44e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042e39c(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_14 = &LAB_0042e44e;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  cVar2 = FUN_0042d348(*(undefined4 *)(in_stack_00000004 + -4));
  if (cVar2 == '\r') {
    FUN_0042edc0(*(undefined4 *)(in_stack_00000004 + -4));
    FUN_00407300(&local_8);
    FUN_00425550(*(undefined4 *)(in_stack_00000004 + -8),*(undefined4 *)(in_stack_00000004 + -0xc),
                 local_8);
  }
  else {
    uVar3 = *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x18);
    uVar5 = *(undefined4 *)(in_stack_00000004 + -0xc);
    uVar4 = 0;
    FUN_0042ddb8(*(undefined4 *)(in_stack_00000004 + -4),&local_c);
    uVar3 = FUN_0042c8b0(PTR_PTR_0042c850,1,*(undefined4 *)(in_stack_00000004 + -8),local_c,uVar4,
                         uVar5,uVar3);
    FUN_00428b94(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x30),uVar3);
  }
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0042e455;
  puStack_14 = (undefined1 *)0x42e445;
  FUN_004052dc(&local_c,uStack_18,puVar1);
  puStack_14 = (undefined1 *)0x42e44d;
  FUN_00407300(&local_8);
  return;
}

