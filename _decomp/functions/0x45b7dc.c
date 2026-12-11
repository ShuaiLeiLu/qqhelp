// rea decompile_all
// name: FUN_0045b7dc
// address: 0x45b7dc
// body: available
// range: 0x45b7dc-0x45b85f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b7dc(int param_1,int param_2,undefined4 param_3,byte param_4)

{
  byte bVar1;
  undefined4 local_c;
  undefined4 local_8;
  
  if ((*(byte *)(param_1 + 0x51) & 0x10) == 0) {
    if ((*(int *)(param_1 + 0x48) < 0x8001) && (*(int *)(param_1 + 0x4c) < 0x8001)) {
      bVar1 = FUN_004718c4(CONCAT22(*(short *)(param_2 + 10) >> 0xf,*(undefined2 *)(param_2 + 4)),
                           param_2,param_3,(int)*(short *)(param_2 + 10),
                           (int)*(short *)(param_2 + 8));
      FUN_004045b4(param_1,param_3,bVar1 | param_4);
    }
    else {
      FUN_0045b254(param_1,&local_c);
      bVar1 = FUN_004718c4(*(undefined2 *)(param_2 + 4));
      FUN_004045b4(param_1,param_3,bVar1 | param_4,local_8,local_c);
    }
  }
  return;
}

