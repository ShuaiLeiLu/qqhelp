// rea decompile_all
// name: FUN_0057afb8
// address: 0x57afb8
// body: available
// range: 0x57afb8-0x57b087 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057afb8(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 == 0) || (*(int *)(param_1 + 0x1c) == 0)) {
    uVar2 = 0xfffffffe;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x1c);
    if (param_2 == -1) {
      param_2 = 6;
    }
    if ((((param_2 < 0) || (9 < param_2)) || (param_3 < 0)) || (4 < param_3)) {
      uVar2 = 0xfffffffe;
    }
    else {
      if (((param_3 != *(int *)(iVar1 + 0x88)) ||
          ((&PTR_FUN_0077b51c)[*(int *)(iVar1 + 0x84) * 3] != (&PTR_FUN_0077b51c)[param_2 * 3])) &&
         (*(int *)(param_1 + 8) != 0)) {
        uVar2 = FUN_0057b20c(param_1,5);
      }
      if (param_2 != *(int *)(iVar1 + 0x84)) {
        *(int *)(iVar1 + 0x84) = param_2;
        *(uint *)(iVar1 + 0x80) = (uint)*(ushort *)(&DAT_0077b516 + param_2 * 0xc);
        *(uint *)(iVar1 + 0x8c) = (uint)*(ushort *)(&DAT_0077b514 + param_2 * 0xc);
        *(uint *)(iVar1 + 0x90) = (uint)*(ushort *)(&DAT_0077b518 + param_2 * 0xc);
        *(uint *)(iVar1 + 0x7c) = (uint)*(ushort *)(&DAT_0077b51a + param_2 * 0xc);
      }
      *(int *)(iVar1 + 0x88) = param_3;
    }
  }
  return uVar2;
}

