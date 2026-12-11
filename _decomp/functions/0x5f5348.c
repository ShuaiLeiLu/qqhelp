// rea decompile_all
// name: FUN_005f5348
// address: 0x5f5348
// body: available
// range: 0x5f5348-0x5f5426 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f5348(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  short *psVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  byte local_198 [128];
  undefined1 local_118 [256];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_10 = *(int *)(*(int *)(param_1 + 0x1cc) + 0x18);
  local_8 = param_2 >> 2;
  local_c = param_3 >> 3;
  iVar5 = local_c * 0x20 + 2;
  iVar4 = local_8 * 0x20 + 4;
  local_14 = (param_4 >> 2) * 0x20 + 4;
  uVar1 = FUN_005f4f90(param_1,iVar4,iVar5,local_118,local_14);
  FUN_005f51d0(param_1,iVar4,iVar5,local_198,local_118,uVar1,local_14);
  local_8 = local_8 * 4;
  local_c = local_c * 8;
  pbVar3 = local_198;
  local_18 = 0;
  do {
    iVar4 = 0;
    do {
      psVar2 = (short *)(*(int *)(local_10 + (local_8 + local_18) * 4) + (local_c + iVar4) * 0x40 +
                        (param_4 >> 2) * 8);
      iVar5 = 0;
      do {
        *psVar2 = *pbVar3 + 1;
        pbVar3 = pbVar3 + 1;
        psVar2 = psVar2 + 1;
        iVar5 = iVar5 + 1;
      } while (iVar5 < 4);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    local_18 = local_18 + 1;
  } while (local_18 < 4);
  return;
}

