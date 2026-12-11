// rea decompile_all
// name: FUN_00401b58
// address: 0x401b58
// body: available
// range: 0x401b58-0x401c9a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00401b58(int param_1,int param_2,int *param_3)

{
  uint uVar1;
  undefined4 *local_24;
  int local_20;
  undefined4 local_1c;
  int local_18 [2];
  
  uVar1 = param_2 + 0x3fffU & 0xffffc000;
LAB_00401b7b:
  do {
    for (local_24 = DAT_007885fc;
        ((undefined4 **)local_24 != &DAT_007885fc && (param_1 != local_24[2]));
        local_24 = (undefined4 *)*local_24) {
    }
    if (param_1 == local_24[2]) {
      if ((int)uVar1 <= (int)local_24[3]) goto LAB_00401c41;
      FUN_004017f4(local_24[2] + local_24[3],uVar1 - local_24[3],&local_20);
      if (local_20 != 0) {
        FUN_00401644(&DAT_007885fc,&local_20,local_18);
        if (local_18[0] == 0) {
          FUN_0040186c(local_20,local_1c,local_18);
          *param_3 = 0;
          return;
        }
        goto LAB_00401b7b;
      }
    }
    FUN_004017f4(param_1,uVar1,&local_20);
    if (local_20 == 0) {
LAB_00401c41:
      if ((param_1 != local_24[2]) || ((int)local_24[3] < (int)uVar1)) {
        *param_3 = 0;
        return;
      }
      FUN_00401934(local_24[2],uVar1,param_3);
      if (*param_3 == 0) {
        return;
      }
      local_24[2] = local_24[2] + param_3[1];
      local_24[3] = local_24[3] - param_3[1];
      if (local_24[3] == 0) {
        FUN_00401610(local_24);
        return;
      }
      return;
    }
    FUN_00401644(&DAT_007885fc,&local_20,local_18);
    if (local_18[0] == 0) {
      FUN_0040186c(local_20,local_1c,local_18);
      *param_3 = 0;
      return;
    }
  } while( true );
}

