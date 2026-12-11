// rea decompile_all
// name: FUN_0064ad2c
// address: 0x64ad2c
// body: available
// range: 0x64ad2c-0x64adab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64ad47 (push 0x64adac followed by fs-segment stack chaining); handler 0x64adac lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064ad2c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  uint uVar3;
  uint *puVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  uint local_c;
  byte local_5;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)0x0;
  puStack_24 = &LAB_0064adac;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_28;
  local_5 = DAT_0064adc0;
  FUN_0064b0f8(param_1,&local_10,param_3,&local_c);
  piVar2 = local_10;
  (**(code **)(*local_10 + 0x5c))();
  FUN_00407410();
  puVar1 = puStack_28;
  if (local_c != 0) {
    uVar3 = 0;
    puVar4 = &DAT_00785cb8;
    do {
      if (((*puVar4 & local_c) != 0) && ((byte)uVar3 < 8)) {
        (&local_5)[(int)(uVar3 & 0x7f) >> 3] =
             (&local_5)[(int)(uVar3 & 0x7f) >> 3] | '\x01' << (uVar3 & 7);
      }
      uVar3 = uVar3 + 1;
      puVar4 = puVar4 + 1;
    } while ((char)uVar3 != '\x03');
  }
  *in_FS_OFFSET = piVar2;
  puStack_28 = &LAB_0064adb3;
  FUN_00407300(&local_10,piVar2,puVar1);
  return;
}

