// rea decompile_all
// name: FUN_0052c484
// address: 0x52c484
// body: available
// range: 0x52c484-0x52c49b inclusive
// range: 0x52c4b0-0x52c5cc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052c484(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  
  switch(*(undefined1 *)(param_1 + 0x30)) {
  case 0:
    iVar2 = (int)*(uint *)(param_1 + 0x58) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x58) & 1) != 0);
    }
    *(int *)(param_1 + 0xc4) = *(int *)(*(int *)(param_4 + -4) + 0x6c) - iVar2;
    break;
  case 1:
    *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(*(int *)(param_4 + -4) + 0x74);
    break;
  case 2:
    *(int *)(param_1 + 0xc4) = *(int *)(*(int *)(param_4 + -4) + 0x7c) - *(int *)(param_1 + 0x58);
    break;
  case 3:
    iVar2 = (int)*(uint *)(param_1 + 0x58) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x58) & 1) != 0);
    }
    *(int *)(param_1 + 0xc4) = *(int *)(*(int *)(param_4 + -4) + 0x6c) - iVar2;
    break;
  case 4:
    iVar2 = (int)*(uint *)(param_1 + 0x58) >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x58) & 1) != 0);
    }
    *(int *)(param_1 + 0xc4) = *(int *)(*(int *)(param_4 + -4) + 0x6c) - iVar2;
  }
  *(int *)(param_1 + 0xcc) = *(int *)(param_1 + 0xc4) + *(int *)(param_1 + 0x58);
  cVar1 = *(char *)(param_1 + 0x31);
  if (cVar1 == '\0') {
    iVar2 = *(int *)(param_4 + -8);
    *(int *)(param_1 + 0xc0) = iVar2;
    *(int *)(param_1 + 200) = iVar2 + *(int *)(param_1 + 0x5c);
    *(int *)(param_4 + -8) = *(int *)(param_4 + -8) + *(int *)(param_1 + 0x5c);
    return;
  }
  if (cVar1 == '\x01') {
    iVar2 = *(int *)(param_4 + -0xc);
    *(int *)(param_1 + 0xc0) = iVar2;
    *(int *)(param_1 + 200) = iVar2 + *(int *)(param_1 + 0x5c);
    *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + *(int *)(param_1 + 0x5c);
    return;
  }
  if (cVar1 == '\x02') {
    iVar2 = *(int *)(param_4 + -0x10);
    *(int *)(param_1 + 0xc0) = iVar2;
    *(int *)(param_1 + 200) = iVar2 + *(int *)(param_1 + 0x5c);
    *(int *)(param_4 + -0x10) = *(int *)(param_4 + -0x10) + *(int *)(param_1 + 0x5c);
    return;
  }
  if (cVar1 == '\x03') {
    iVar2 = *(int *)(param_4 + -0x14);
    *(int *)(param_1 + 0xc0) = iVar2;
    *(int *)(param_1 + 200) = iVar2 + *(int *)(param_1 + 0x5c);
    *(int *)(param_4 + -0x14) = *(int *)(param_4 + -0x14) + *(int *)(param_1 + 0x5c);
  }
  return;
}

