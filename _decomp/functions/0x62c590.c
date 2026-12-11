// rea decompile_all
// name: FUN_0062c590
// address: 0x62c590
// body: available
// range: 0x62c590-0x62c60d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062c590(undefined4 *param_1,byte *param_2)

{
  uint uVar1;
  int iVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte local_2e [2];
  undefined1 local_2c [32];
  undefined1 *local_c;
  byte *local_8;
  
  pbVar3 = local_2e;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined4 *)pbVar3 = *param_1;
    param_1 = param_1 + 1;
    pbVar3 = pbVar3 + 4;
  }
  *(undefined2 *)pbVar3 = *(undefined2 *)param_1;
  pbVar3 = local_2e;
  pbVar4 = param_2;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined4 *)pbVar4 = *(undefined4 *)pbVar3;
    pbVar3 = pbVar3 + 4;
    pbVar4 = pbVar4 + 4;
  }
  *(undefined2 *)pbVar4 = *(undefined2 *)pbVar3;
  if ((local_2e[0] & 1) != 0) {
    local_c = local_2c;
    local_8 = param_2 + 2;
    *local_8 = 0;
    *param_2 = local_2e[0] + 1;
    FUN_0062c190(&local_8,local_c,local_2e[0]);
  }
  uVar1 = (uint)(*param_2 >> 1);
  if (uVar1 < 0x20) {
    do {
      param_2[uVar1 + 2] = 0;
      uVar1 = uVar1 + 1;
    } while (uVar1 != 0x20);
  }
  return;
}

