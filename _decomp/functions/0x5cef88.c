// rea decompile_all
// name: FUN_005cef88
// address: 0x5cef88
// body: available
// range: 0x5cef88-0x5cefb2 inclusive
// range: 0x5cf09f-0x5cf0c6 inclusive
// range: 0x5cf133-0x5cf153 inclusive
// range: 0x5cf184-0x5cf67b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cef88(undefined4 param_1,int param_2,undefined4 param_3)

{
  if (param_2 < -0x7ff6fcc4) {
    if (param_2 == -0x7ff6fcc5) {
      FUN_004077e0(PTR_PTR_00786adc,param_3);
      return;
    }
    switch(param_2) {
    case -0x7ff6fd00:
      FUN_004077e0(PTR_PTR_00786884,param_3);
      return;
    case -0x7ff6fcff:
      FUN_004077e0(PTR_PTR_00786824,param_3);
      return;
    case -0x7ff6fcfe:
      FUN_004077e0(PTR_PTR_00786480,param_3);
      return;
    case -0x7ff6fcfd:
      FUN_004077e0(PTR_PTR_007875b0,param_3);
      return;
    case -0x7ff6fcfc:
      FUN_004077e0(PTR_PTR_00787394,param_3);
      return;
    case -0x7ff6fcfb:
      FUN_004077e0(PTR_PTR_00786ae0,param_3);
      return;
    case -0x7ff6fcfa:
      FUN_004077e0(PTR_PTR_007876a0,param_3);
      return;
    case -0x7ff6fcf9:
      FUN_004077e0(PTR_PTR_00786438,param_3);
      return;
    case -0x7ff6fcf8:
      FUN_004077e0(PTR_PTR_00786d44,param_3);
      return;
    case -0x7ff6fcf7:
      FUN_004077e0(PTR_PTR_00786870,param_3);
      return;
    case -0x7ff6fcf6:
      FUN_004077e0(PTR_PTR_00786d10,param_3);
      return;
    case -0x7ff6fcf5:
      FUN_004077e0(PTR_PTR_00786900,param_3);
      return;
    case -0x7ff6fcf4:
      FUN_004077e0(PTR_PTR_00786f6c,param_3);
      return;
    case -0x7ff6fcf3:
      FUN_004077e0(PTR_PTR_00786f84,param_3);
      return;
    case -0x7ff6fcf2:
      FUN_004077e0(PTR_PTR_007865a0,param_3);
      return;
    case -0x7ff6fcf1:
      FUN_004077e0(PTR_PTR_00786570,param_3);
      return;
    case -0x7ff6fcf0:
      FUN_004077e0(PTR_PTR_00786820,param_3);
      return;
    case -0x7ff6fcef:
      FUN_004077e0(PTR_PTR_00787074,param_3);
      return;
    case -0x7ff6fcea:
      FUN_004077e0(PTR_PTR_007875d8,param_3);
      return;
    case -0x7ff6fce9:
      FUN_004077e0(PTR_PTR_00787350,param_3);
      return;
    case -0x7ff6fce8:
      FUN_004077e0(PTR_PTR_00787168,param_3);
      return;
    case -0x7ff6fce0:
      FUN_004077e0(PTR_PTR_007867e0,param_3);
      return;
    case -0x7ff6fcdf:
      FUN_004077e0(PTR_PTR_00786dfc,param_3);
      return;
    case -0x7ff6fcde:
      FUN_004077e0(PTR_PTR_007865e4,param_3);
      return;
    case -0x7ff6fcdc:
      FUN_004077e0(PTR_PTR_00787464,param_3);
      return;
    case -0x7ff6fcdb:
      FUN_004077e0(PTR_PTR_00787318,param_3);
      return;
    case -0x7ff6fcda:
      FUN_004077e0(PTR_PTR_007868cc,param_3);
      return;
    case -0x7ff6fcd9:
      FUN_004077e0(PTR_PTR_00786f58,param_3);
      return;
    case -0x7ff6fcd8:
      FUN_004077e0(PTR_PTR_0078659c,param_3);
      return;
    case -0x7ff6fcd7:
      FUN_004077e0(PTR_PTR_00786a7c,param_3);
      return;
    case -0x7ff6fcd0:
      FUN_004077e0(PTR_PTR_00786bd8,param_3);
      return;
    case -0x7ff6fccf:
      FUN_004077e0(PTR_PTR_00786bf0,param_3);
      return;
    case -0x7ff6fcce:
      FUN_004077e0(PTR_PTR_007875c4,param_3);
      return;
    case -0x7ff6fccd:
      FUN_004077e0(PTR_PTR_00786840,param_3);
      return;
    case -0x7ff6fccc:
      FUN_004077e0(PTR_PTR_007864c0,param_3);
      return;
    case -0x7ff6fccb:
      FUN_004077e0(PTR_PTR_0078686c,param_3);
      return;
    case -0x7ff6fcca:
      FUN_004077e0(PTR_PTR_007873ec,param_3);
      return;
    case -0x7ff6fcc9:
      FUN_004077e0(PTR_PTR_007876b4,param_3);
      return;
    case -0x7ff6fcc8:
      FUN_004077e0(PTR_PTR_007870d8,param_3);
      return;
    case -0x7ff6fcc7:
      FUN_004077e0(PTR_PTR_007869f0,param_3);
      return;
    case -0x7ff6fcc6:
      FUN_004077e0(PTR_PTR_007875d4,param_3);
      return;
    }
  }
  else if (param_2 < -0x7ff6fca8) {
    if (param_2 == -0x7ff6fca9) {
      FUN_004077e0(PTR_PTR_007866b0,param_3);
      return;
    }
    switch(param_2) {
    case -0x7ff6fcc4:
      FUN_004077e0(PTR_PTR_007870f8,param_3);
      return;
    case -0x7ff6fcc3:
      FUN_004077e0(PTR_PTR_00787370,param_3);
      return;
    case -0x7ff6fcc2:
      FUN_004077e0(PTR_PTR_00786650,param_3);
      return;
    case -0x7ff6fcc1:
      FUN_004077e0(PTR_PTR_007876f4,param_3);
      return;
    case -0x7ff6fcc0:
      FUN_004077e0(PTR_PTR_00787640,param_3);
      return;
    case -0x7ff6fcbf:
      FUN_004077e0(PTR_PTR_007875ac,param_3);
      return;
    case -0x7ff6fcbe:
      FUN_004077e0(PTR_PTR_00786538,param_3);
      return;
    case -0x7ff6fcbd:
      FUN_004077e0(PTR_PTR_007866d8,param_3);
      return;
    case -0x7ff6fcbb:
      FUN_004077e0(PTR_PTR_00786c68,param_3);
      return;
    case -0x7ff6fcba:
      FUN_004077e0(PTR_PTR_0078677c,param_3);
      return;
    case -0x7ff6fcb9:
      FUN_004077e0(PTR_PTR_00786a50,param_3);
      return;
    case -0x7ff6fcb8:
      FUN_004077e0(PTR_PTR_0078656c,param_3);
      return;
    case -0x7ff6fcb7:
      FUN_004077e0(PTR_PTR_00786868,param_3);
      return;
    case -0x7ff6fcb0:
      FUN_004077e0(PTR_PTR_0078769c,param_3);
      return;
    case -0x7ff6fcaf:
      FUN_004077e0(PTR_PTR_00787664,param_3);
      return;
    case -0x7ff6fcae:
      FUN_004077e0(PTR_PTR_00787674,param_3);
      return;
    case -0x7ff6fcad:
      FUN_004077e0(PTR_PTR_00786ad4,param_3);
      return;
    case -0x7ff6fcac:
      FUN_004077e0(PTR_PTR_007871a0,param_3);
      return;
    case -0x7ff6fcab:
      FUN_004077e0(PTR_PTR_00786424,param_3);
      return;
    case -0x7ff6fcaa:
      FUN_004077e0(PTR_PTR_007865e0,param_3);
      return;
    }
  }
  else if (param_2 < 1) {
    if (param_2 == 0) {
      FUN_004077e0(PTR_PTR_00786574,param_3);
      return;
    }
    switch(param_2) {
    case -0x7ff6fca8:
      FUN_004077e0(PTR_PTR_00786dc8,param_3);
      return;
    case -0x7ff6fca7:
      FUN_004077e0(PTR_PTR_00786fec,param_3);
      return;
    case -0x7ff6fca6:
      FUN_004077e0(PTR_PTR_00786864,param_3);
      return;
    case -0x7ff6fca5:
      FUN_004077e0(PTR_PTR_00787560,param_3);
      return;
    case -0x7ff6fca3:
      FUN_004077e0(PTR_PTR_007874dc,param_3);
      return;
    case -0x7ff6fca2:
      FUN_004077e0(PTR_PTR_00786cd8,param_3);
      return;
    case -0x7ff6fca1:
      FUN_004077e0(PTR_PTR_0078698c,param_3);
      return;
    case -0x7ff6fc9f:
      FUN_004077e0(PTR_PTR_00787328,param_3);
      return;
    case -0x7ff6fc9e:
      FUN_004077e0(PTR_PTR_007869ec,param_3);
      return;
    case -0x7ff6fc9d:
      FUN_004077e0(PTR_PTR_00786d94,param_3);
      return;
    }
  }
  else if (param_2 < 0x90321) {
    if (param_2 == 0x90320) {
      FUN_004077e0(PTR_PTR_00786cc4,param_3);
      return;
    }
    if (param_2 == 0x90312) {
      FUN_004077e0(PTR_PTR_00787718,param_3);
      return;
    }
    if (param_2 == 0x90313) {
      FUN_004077e0(PTR_PTR_00786bbc,param_3);
      return;
    }
    if (param_2 == 0x90314) {
      FUN_004077e0(PTR_PTR_0078743c,param_3);
      return;
    }
    if (param_2 == 0x90315) {
      FUN_004077e0(PTR_PTR_00787678,param_3);
      return;
    }
  }
  else {
    if (param_2 == 0x90321) {
      FUN_004077e0(PTR_PTR_00786f00,param_3);
      return;
    }
    if (param_2 == 0x90323) {
      FUN_004077e0(PTR_PTR_007867d0,param_3);
      return;
    }
    if (param_2 == 0x9035c) {
      FUN_004077e0(PTR_PTR_00786e88,param_3);
      return;
    }
    if (param_2 == 0x90360) {
      FUN_004077e0(PTR_PTR_0078672c,param_3);
      return;
    }
  }
  FUN_004077e0(PTR_PTR_00787688,param_3);
  return;
}

