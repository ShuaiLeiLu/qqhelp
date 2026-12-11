// rea decompile_all
// name: FUN_00433370
// address: 0x433370
// body: available
// range: 0x433370-0x43343e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 * FUN_00433370(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined1 *local_10;
  
  if (DAT_0078ac3c == (undefined1 *)0x0) {
    puVar2 = VirtualAlloc((LPVOID)0x0,0x1000,0x1000,0x40);
    *puVar2 = DAT_0078ac38;
    FUN_00403188(&DAT_007763ac,puVar2 + 1,2);
    uVar3 = FUN_00433368((int)puVar2 + 5,&LAB_00433348);
    *(undefined4 *)((int)puVar2 + 6) = uVar3;
    local_10 = (undefined1 *)((int)puVar2 + 10);
    do {
      *local_10 = 0xe8;
      uVar3 = FUN_00433368(local_10,puVar2 + 1);
      *(undefined4 *)(local_10 + 1) = uVar3;
      *(undefined1 **)(local_10 + 5) = DAT_0078ac3c;
      DAT_0078ac3c = local_10;
      local_10 = local_10 + 0xd;
    } while ((int)local_10 - (int)puVar2 < 0xffc);
    DAT_0078ac38 = puVar2;
  }
  puVar1 = DAT_0078ac3c;
  puVar2 = (undefined4 *)(DAT_0078ac3c + 5);
  DAT_0078ac3c = (undefined1 *)*(undefined4 *)(DAT_0078ac3c + 5);
  *puVar2 = in_stack_00000004;
  *(undefined4 *)(puVar1 + 9) = in_stack_00000008;
  return puVar1;
}

