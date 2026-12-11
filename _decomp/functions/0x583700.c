// rea decompile_all
// name: FUN_00583700
// address: 0x583700
// body: available
// range: 0x583700-0x583e2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00583700(undefined4 param_1,int *param_2)

{
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_00583648(param_1,&local_50,0x40);
  local_60 = *param_2;
  local_5c = param_2[1];
  local_58 = param_2[2];
  local_54 = param_2[3];
  FUN_00583578(&local_60,local_5c,local_58,0xd76aa478,7,local_50,local_54);
  FUN_00583578(&local_54,local_60,local_5c,0xe8c7b756,0xc,local_4c,local_58);
  FUN_00583578(&local_58,local_54,local_60,0x242070db,0x11,local_48,local_5c);
  FUN_00583578(&local_5c,local_58,local_54,0xc1bdceee,0x16,local_44,local_60);
  FUN_00583578(&local_60,local_5c,local_58,0xf57c0faf,7,local_40,local_54);
  FUN_00583578(&local_54,local_60,local_5c,0x4787c62a,0xc,local_3c,local_58);
  FUN_00583578(&local_58,local_54,local_60,0xa8304613,0x11,local_38,local_5c);
  FUN_00583578(&local_5c,local_58,local_54,0xfd469501,0x16,local_34,local_60);
  FUN_00583578(&local_60,local_5c,local_58,0x698098d8,7,local_30,local_54);
  FUN_00583578(&local_54,local_60,local_5c,0x8b44f7af,0xc,local_2c,local_58);
  FUN_00583578(&local_58,local_54,local_60,0xffff5bb1,0x11,local_28,local_5c);
  FUN_00583578(&local_5c,local_58,local_54,0x895cd7be,0x16,local_24,local_60);
  FUN_00583578(&local_60,local_5c,local_58,0x6b901122,7,local_20,local_54);
  FUN_00583578(&local_54,local_60,local_5c,0xfd987193,0xc,local_1c,local_58);
  FUN_00583578(&local_58,local_54,local_60,0xa679438e,0x11,local_18,local_5c);
  FUN_00583578(&local_5c,local_58,local_54,0x49b40821,0x16,local_14,local_60);
  FUN_005835ac(&local_60,local_5c,local_58,0xf61e2562,5,local_4c,local_54);
  FUN_005835ac(&local_54,local_60,local_5c,0xc040b340,9,local_38,local_58);
  FUN_005835ac(&local_58,local_54,local_60,0x265e5a51,0xe,local_24,local_5c);
  FUN_005835ac(&local_5c,local_58,local_54,0xe9b6c7aa,0x14,local_50,local_60);
  FUN_005835ac(&local_60,local_5c,local_58,0xd62f105d,5,local_3c,local_54);
  FUN_005835ac(&local_54,local_60,local_5c,0x2441453,9,local_28,local_58);
  FUN_005835ac(&local_58,local_54,local_60,0xd8a1e681,0xe,local_14,local_5c);
  FUN_005835ac(&local_5c,local_58,local_54,0xe7d3fbc8,0x14,local_40,local_60);
  FUN_005835ac(&local_60,local_5c,local_58,0x21e1cde6,5,local_2c,local_54);
  FUN_005835ac(&local_54,local_60,local_5c,0xc33707d6,9,local_18,local_58);
  FUN_005835ac(&local_58,local_54,local_60,0xf4d50d87,0xe,local_44,local_5c);
  FUN_005835ac(&local_5c,local_58,local_54,0x455a14ed,0x14,local_30,local_60);
  FUN_005835ac(&local_60,local_5c,local_58,0xa9e3e905,5,local_1c,local_54);
  FUN_005835ac(&local_54,local_60,local_5c,0xfcefa3f8,9,local_48,local_58);
  FUN_005835ac(&local_58,local_54,local_60,0x676f02d9,0xe,local_34,local_5c);
  FUN_005835ac(&local_5c,local_58,local_54,0x8d2a4c8a,0x14,local_20,local_60);
  FUN_005835e0(&local_60,local_5c,local_58,0xfffa3942,4,local_3c,local_54);
  FUN_005835e0(&local_54,local_60,local_5c,0x8771f681,0xb,local_30,local_58);
  FUN_005835e0(&local_58,local_54,local_60,0x6d9d6122,0x10,local_24,local_5c);
  FUN_005835e0(&local_5c,local_58,local_54,0xfde5380c,0x17,local_18,local_60);
  FUN_005835e0(&local_60,local_5c,local_58,0xa4beea44,4,local_4c,local_54);
  FUN_005835e0(&local_54,local_60,local_5c,0x4bdecfa9,0xb,local_40,local_58);
  FUN_005835e0(&local_58,local_54,local_60,0xf6bb4b60,0x10,local_34,local_5c);
  FUN_005835e0(&local_5c,local_58,local_54,0xbebfbc70,0x17,local_28,local_60);
  FUN_005835e0(&local_60,local_5c,local_58,0x289b7ec6,4,local_1c,local_54);
  FUN_005835e0(&local_54,local_60,local_5c,0xeaa127fa,0xb,local_50,local_58);
  FUN_005835e0(&local_58,local_54,local_60,0xd4ef3085,0x10,local_44,local_5c);
  FUN_005835e0(&local_5c,local_58,local_54,0x4881d05,0x17,local_38,local_60);
  FUN_005835e0(&local_60,local_5c,local_58,0xd9d4d039,4,local_2c,local_54);
  FUN_005835e0(&local_54,local_60,local_5c,0xe6db99e5,0xb,local_20,local_58);
  FUN_005835e0(&local_58,local_54,local_60,0x1fa27cf8,0x10,local_14,local_5c);
  FUN_005835e0(&local_5c,local_58,local_54,0xc4ac5665,0x17,local_48,local_60);
  FUN_00583614(&local_60,local_5c,local_58,0xf4292244,6,local_50,local_54);
  FUN_00583614(&local_54,local_60,local_5c,0x432aff97,10,local_34,local_58);
  FUN_00583614(&local_58,local_54,local_60,0xab9423a7,0xf,local_18,local_5c);
  FUN_00583614(&local_5c,local_58,local_54,0xfc93a039,0x15,local_3c,local_60);
  FUN_00583614(&local_60,local_5c,local_58,0x655b59c3,6,local_20,local_54);
  FUN_00583614(&local_54,local_60,local_5c,0x8f0ccc92,10,local_44,local_58);
  FUN_00583614(&local_58,local_54,local_60,0xffeff47d,0xf,local_28,local_5c);
  FUN_00583614(&local_5c,local_58,local_54,0x85845dd1,0x15,local_4c,local_60);
  FUN_00583614(&local_60,local_5c,local_58,0x6fa87e4f,6,local_30,local_54);
  FUN_00583614(&local_54,local_60,local_5c,0xfe2ce6e0,10,local_14,local_58);
  FUN_00583614(&local_58,local_54,local_60,0xa3014314,0xf,local_38,local_5c);
  FUN_00583614(&local_5c,local_58,local_54,0x4e0811a1,0x15,local_1c,local_60);
  FUN_00583614(&local_60,local_5c,local_58,0xf7537e82,6,local_40,local_54);
  FUN_00583614(&local_54,local_60,local_5c,0xbd3af235,10,local_24,local_58);
  FUN_00583614(&local_58,local_54,local_60,0x2ad7d2bb,0xf,local_48,local_5c);
  FUN_00583614(&local_5c,local_58,local_54,0xeb86d391,0x15,local_2c,local_60);
  *param_2 = *param_2 + local_60;
  param_2[1] = param_2[1] + local_5c;
  param_2[2] = param_2[2] + local_58;
  param_2[3] = param_2[3] + local_54;
  return;
}

