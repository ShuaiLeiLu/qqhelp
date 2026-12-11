// rea decompile_all
// name: FUN_00420488
// address: 0x420488
// body: available
// range: 0x420488-0x4204c0 inclusive
// range: 0x4204ed-0x42059d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00420488(ushort *param_1,undefined4 param_2,undefined4 param_3)

{
  longlong lVar1;
  uint uVar2;
  bool bVar3;
  uint local_8;
  
  bVar3 = false;
  local_8 = FUN_0041c184(param_1);
  uVar2 = FUN_0041c184(param_2);
  switch(param_3) {
  case 0:
    bVar3 = SCARRY4(local_8,uVar2);
    local_8 = local_8 + uVar2;
    break;
  case 1:
    bVar3 = SBORROW4(local_8,uVar2);
    local_8 = local_8 - uVar2;
    break;
  case 2:
    lVar1 = (longlong)(int)local_8;
    local_8 = (uint)(lVar1 * (int)uVar2);
    bVar3 = (longlong)(int)local_8 != lVar1 * (int)uVar2;
    break;
  case 3:
    bVar3 = true;
    break;
  case 4:
    local_8 = (int)local_8 / (int)uVar2;
    break;
  case 5:
    local_8 = (int)local_8 % (int)uVar2;
    break;
  case 6:
    local_8 = local_8 << ((byte)uVar2 & 0x1f);
    break;
  case 7:
    local_8 = local_8 >> ((byte)uVar2 & 0x1f);
    break;
  case 8:
    local_8 = local_8 & uVar2;
    break;
  case 9:
    local_8 = local_8 | uVar2;
    break;
  case 10:
    local_8 = local_8 ^ uVar2;
    break;
  default:
    FUN_0041ac98();
  }
  if (bVar3) {
    FUN_00420380(param_1,param_2,param_3);
  }
  else {
    if ((*param_1 & 0xbfe8) != 0) {
      FUN_0041b3b8(param_1);
    }
    *(uint *)(param_1 + 4) = local_8;
    *param_1 = 3;
  }
  return;
}

