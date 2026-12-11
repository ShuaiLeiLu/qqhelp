// rea decompile_all
// name: FUN_0049faec
// address: 0x49faec
// body: available
// range: 0x49faec-0x49fbe2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0049faec(int param_1,undefined4 param_2,int param_3,int param_4,undefined4 *param_5,
                undefined4 *param_6,undefined4 param_7,undefined4 param_8)

{
  int local_14;
  
  local_14 = FUN_0049f4e4(param_3,param_1,0x101,param_4,param_8,param_6,&DAT_00777524,&DAT_007774a8)
  ;
  if (local_14 == 0) {
    local_14 = FUN_0049f4e4(param_1 * 4 + param_3,param_2,0,param_4,param_7,param_5,&DAT_00777618,
                            &DAT_007775a0);
    if (local_14 == 0) {
      local_14 = 0;
    }
    else {
      if (local_14 == -3) {
        *(char **)(param_4 + 0x18) = s_oversubscribed_literal_length_tr_007776e0;
      }
      else if (local_14 == -5) {
        FUN_0049fde4(*param_5,param_4);
        *(char **)(param_4 + 0x18) = s_incomplete_literal_length_tree_00777703;
        local_14 = -3;
      }
      FUN_0049fde4(*param_6,param_4);
    }
  }
  else if (local_14 == -3) {
    *(char **)(param_4 + 0x18) = s_oversubscribed_literal_length_tr_007776e0;
  }
  else if (local_14 == -5) {
    FUN_0049fde4(*param_6,param_4);
    *(char **)(param_4 + 0x18) = s_incomplete_literal_length_tree_00777703;
    local_14 = -3;
  }
  return local_14;
}

