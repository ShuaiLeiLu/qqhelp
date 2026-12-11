// rea decompile_all
// name: FUN_00573fb0
// address: 0x573fb0
// body: available
// range: 0x573fb0-0x57401f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00573fb0(undefined4 param_1,LONG *param_2,LPRECT param_3)

{
  LONG LVar1;
  LONG LVar2;
  int *piVar3;
  int *piVar4;
  byte bVar5;
  int aiStackY_17f4 [1521];
  LONG local_10;
  LONG local_c;
  int local_8;
  
  bVar5 = 0;
  LVar1 = *param_2;
  LVar2 = param_2[1];
  local_10 = param_2[2];
  local_c = param_2[3];
  local_8 = param_1;
  FUN_00573f54(LVar1,LVar2,local_c,aiStackY_17f4 + 0x5fc);
  FUN_00573f54(local_10 + -1,LVar2,local_c,aiStackY_17f4 + 0x5fc);
  FUN_00573ef8(LVar1,local_10,LVar2,aiStackY_17f4 + 0x5fc);
  FUN_00573ef8(LVar1,local_10,local_c + -1,aiStackY_17f4 + 0x5fc);
  piVar3 = (int *)((int)param_3 + (uint)bVar5 * -8 + 4);
  param_3->left = LVar1;
  piVar4 = piVar3 + (uint)bVar5 * -2 + 1;
  *piVar3 = aiStackY_17f4[(uint)bVar5 * -2 + 0x5f8];
  *piVar4 = *(int *)((int)&stack0xfffffff0 + ((uint)bVar5 * -2 + (uint)bVar5 * -2) * 4);
  piVar4[(uint)bVar5 * -2 + 1] =
       ((int *)((int)&stack0xfffffff0 + ((uint)bVar5 * -2 + (uint)bVar5 * -2) * 4))
       [(uint)bVar5 * -2 + 1];
  InflateRect(param_3,-1,-1);
  return;
}

