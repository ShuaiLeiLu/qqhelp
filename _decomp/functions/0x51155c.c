// rea decompile_all
// name: FUN_0051155c
// address: 0x51155c
// body: available
// range: 0x51155c-0x511623 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051155c(undefined4 param_1,int param_2,byte *param_3,int param_4)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int local_28;
  int local_14;
  
  if (-1 < param_2) {
    if (-1 < param_2) {
      local_28 = param_2 + 1;
      local_14 = 0;
      do {
        uVar4 = *param_3 & 0x7f;
        iVar5 = -uVar4;
        uVar2 = *param_3 & 0x7f;
        if (iVar5 <= (int)uVar2) {
          iVar3 = uVar2 + uVar4 + 1;
          do {
            FUN_00511500(0,param_2,local_14 - iVar5);
            iVar5 = iVar5 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        uVar1 = FUN_00511514(0,0xff);
        *(undefined1 *)(param_4 + local_14) = uVar1;
        local_14 = local_14 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != 0);
    }
    FUN_00403188(param_4,param_1,param_2 + 1);
  }
  return;
}

