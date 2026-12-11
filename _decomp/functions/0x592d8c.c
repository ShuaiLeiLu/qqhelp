// rea decompile_all
// name: FUN_00592d8c
// address: 0x592d8c
// body: available
// range: 0x592d8c-0x592e76 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00592d8c(byte *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  byte *local_18;
  int local_14;
  
  iVar1 = (param_2 + 2) / 3;
  FUN_00405928(param_3,iVar1 << 2);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    local_18 = param_1;
    local_14 = iVar1;
    do {
      uVar4 = 0;
      iVar3 = 3;
      do {
        uVar4 = uVar4 * 0x100 + (uint)*local_18;
        local_18 = local_18 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      iVar3 = 0;
      do {
        iVar2 = thunk_FUN_004057a8(param_3);
        *(undefined1 *)(iVar2 + ((iVar5 * 4 + 3) - iVar3)) = (&DAT_0077f278)[uVar4 & 0x3f];
        uVar4 = uVar4 >> 6;
        iVar3 = iVar3 + 1;
      } while (iVar3 != 4);
      iVar5 = iVar5 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  param_2 = iVar1 * 3 - param_2;
  if (param_2 == 1) {
    iVar5 = thunk_FUN_004057a8(param_3);
    *(undefined1 *)(iVar5 + -1 + iVar1 * 4) = PTR_s__00408d2c_0x11_0077f2b8._0_1_;
  }
  else if (param_2 == 2) {
    iVar5 = thunk_FUN_004057a8(param_3);
    *(undefined1 *)(iVar5 + -2 + iVar1 * 4) = PTR_s__00408d2c_0x11_0077f2b8._0_1_;
    iVar5 = thunk_FUN_004057a8(param_3);
    *(undefined1 *)(iVar5 + -1 + iVar1 * 4) = PTR_s__00408d2c_0x11_0077f2b8._0_1_;
  }
  return;
}

