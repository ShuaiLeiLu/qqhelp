// rea decompile_all
// name: FUN_00420a64
// address: 0x420a64
// body: available
// range: 0x420a64-0x420ab9 inclusive
// range: 0x420ae6-0x420cdc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00420a64(undefined2 *param_1,undefined2 *param_2,int param_3)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar4 = FUN_004202d0(*param_1,param_2,param_3,param_3);
  bVar2 = (&DAT_0077611c)[uVar4 & 0xffff];
  uVar4 = FUN_004202d0(*param_2);
  bVar3 = (&DAT_0077611c)[uVar4 & 0xffff];
  switch((&DAT_0077614c)[(uint)bVar3 + (uint)bVar2 * 0xb]) {
  case 0:
    FUN_0041ac98();
    break;
  case 1:
    FUN_00420844(param_1,param_2,param_3);
    break;
  case 2:
    FUN_00420798(param_1,param_2,param_3);
    break;
  case 3:
    if (param_3 == 3) {
      FUN_00420380(param_1,param_2,3);
    }
    else {
      FUN_00420488(param_1,param_2,param_3);
    }
    break;
  case 4:
    if (param_3 < 4) {
      FUN_00420380(param_1,param_2,param_3);
    }
    else {
      FUN_00420488(param_1,param_2,param_3);
    }
    break;
  case 5:
    FUN_004208dc(param_1,param_2,param_3,bVar3,bVar2);
    break;
  case 6:
    if (param_3 == 0) {
      FUN_0041fed0(param_1,param_2);
    }
    else if (param_3 < 4) {
      FUN_00420380(param_1,param_2,param_3);
    }
    else {
      FUN_00420488(param_1,param_2,param_3);
    }
    break;
  case 7:
    if (param_3 < 8) {
      if (param_3 < 4) {
        FUN_00420380(param_1,param_2,param_3);
      }
      else {
        FUN_00420488(param_1,param_2,param_3);
      }
    }
    else if (param_3 == 8) {
      cVar1 = FUN_0041d244(param_1);
      if ((cVar1 == '\0') || (cVar1 = FUN_0041d244(param_2), cVar1 == '\0')) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      FUN_0041fb38(param_1,uVar5);
    }
    else if (param_3 == 9) {
      cVar1 = FUN_0041d244(param_1);
      if ((cVar1 == '\0') && (cVar1 = FUN_0041d244(param_2), cVar1 == '\0')) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      FUN_0041fb38(param_1,uVar5);
    }
    else if (param_3 == 10) {
      bVar2 = FUN_0041d244(param_1);
      bVar3 = FUN_0041d244(param_2);
      FUN_0041fb38(param_1,bVar2 ^ bVar3);
    }
    break;
  case 8:
    if (param_3 == 0) {
      FUN_00420414(param_1,param_2,0);
    }
    else if (param_3 == 1) {
      FUN_00420414(param_1,param_2,1);
      if ((bVar2 == 8) && (bVar3 == 8)) {
        *param_1 = 5;
      }
    }
    else if (param_3 - 2U < 2) {
      FUN_00420380(param_1,param_2,param_3);
    }
    else {
      FUN_00420488(param_1,param_2,param_3);
    }
    break;
  case 9:
    if (param_3 == 3) {
      FUN_00420380(param_1,param_2,3);
    }
    else {
      FUN_004205a0(param_1,param_2,param_3);
    }
    break;
  case 10:
    FUN_004202f4(param_1,param_2,param_3);
    break;
  default:
    FUN_0041ac98();
  }
  return;
}

