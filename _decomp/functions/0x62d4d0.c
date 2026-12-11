// rea decompile_all
// name: FUN_0062d4d0
// address: 0x62d4d0
// body: available
// range: 0x62d4d0-0x62d4ef inclusive
// range: 0x62d530-0x62d7b9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062d4d0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4)

{
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  local_14 = param_2;
  local_c = param_2;
  switch(param_3) {
  case 0:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s___s_s__0062d7c4,&local_14,1,param_4);
    break;
  case 1:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s___s_s_0062d7d4,&local_14,1,param_4);
    break;
  case 2:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s__s__s_0062d7e4,&local_14,1,param_4);
    break;
  case 3:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s__s_s__0062d7f4,&local_14,1,param_4);
    break;
  case 4:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s___s_s__0062d7c4,&local_14,1,param_4);
    break;
  case 5:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s___s_s_0062d7d4,&local_14,1,param_4);
    break;
  case 6:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s__s__s_0062d7e4,&local_14,1,param_4);
    break;
  case 7:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s__s_s__0062d7f4,&local_14,1,param_4);
    break;
  case 8:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s___s__s_0062d804,&local_14,1,param_4);
    break;
  case 9:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s___s__s_0062d804,&local_14,1,param_4);
    break;
  case 10:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s__s__s__0062d814,&local_14,1,param_4);
    break;
  case 0xb:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s__s__s__0062d814,&local_14,1,param_4);
    break;
  case 0xc:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s__s__s_0062d824,&local_14,1,param_4);
    break;
  case 0xd:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s__s___s_0062d834,&local_14,1,param_4);
    break;
  case 0xe:
    local_10 = 0xb;
    local_8 = 0xb;
    local_c = param_1;
    FUN_0040e878(s___s___s__0062d844,&local_14,1,param_4);
    break;
  case 0xf:
    local_10 = 0xb;
    local_8 = 0xb;
    local_14 = param_1;
    FUN_0040e878(s___s__s__0062d858,&local_14,1,param_4);
  }
  return;
}

