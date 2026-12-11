// rea decompile_all
// name: FUN_00623e48
// address: 0x623e48
// body: available
// range: 0x623e48-0x623edb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00623e48(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  byte bVar4;
  int in_stack_00000004;
  undefined4 *in_stack_00000008;
  undefined4 *in_stack_0000000c;
  undefined4 *in_stack_00000010;
  LPRECT in_stack_00000014;
  int in_stack_00000018;
  undefined4 auStackY_17f0 [1519];
  undefined4 local_14 [4];
  
  bVar4 = 0;
  if (in_stack_00000008 != (undefined4 *)0x0) {
    *in_stack_00000008 = 0;
  }
  if (in_stack_0000000c != (undefined4 *)0x0) {
    *in_stack_0000000c = 0;
  }
  iVar2 = in_stack_00000004;
  if (in_stack_00000004 != 0) {
    iVar2 = in_stack_00000004 + 600;
  }
  FUN_00407318(in_stack_00000008,iVar2);
  FUN_00407300(in_stack_0000000c);
  FUN_00459b50(in_stack_00000004,local_14);
  puVar3 = in_stack_00000010 + (uint)bVar4 * -2 + 1;
  *in_stack_00000010 = local_14[0];
  *puVar3 = auStackY_17f0[(uint)bVar4 * -2 + 0x5f8];
  puVar3[(uint)bVar4 * -2 + 1] = auStackY_17f0[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9];
  (puVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
       (auStackY_17f0 + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9)[(uint)bVar4 * -2 + 1];
  SetRect(in_stack_00000014,0,0,0x7fff,0x7fff);
  *(undefined4 *)(in_stack_00000018 + 4) = 0;
  uVar1 = thunk_FUN_00460934(in_stack_00000004);
  *(undefined4 *)(in_stack_00000018 + 8) = uVar1;
  *(undefined4 *)(in_stack_00000018 + 0xc) = 0;
  *(undefined4 *)(in_stack_00000018 + 0x10) = 0;
  return 0;
}

