// rea decompile_all
// name: FUN_0063eb38
// address: 0x63eb38
// body: available
// range: 0x63eb38-0x63eba3 inclusive
// range: 0x63ebc8-0x63ec72 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063eb38(int param_1,undefined4 param_2)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  
  iVar6 = FUN_0063dea0(param_1);
  if (param_1 != iVar6) {
    uVar8 = FUN_0063dea0(param_1);
    FUN_0063eb38(uVar8,param_2);
    return;
  }
  bVar1 = FUN_004219a0(param_2);
  *(byte *)(param_1 + 0x39) = bVar1 ^ 1;
  cVar2 = FUN_004219a0(param_2);
  if ((cVar2 == '\0') && (cVar2 = FUN_00421a34(param_2), cVar2 == '\0')) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  *(undefined1 *)(param_1 + 0x30) = uVar3;
  if (*(char *)(param_1 + 0x38) != '\0') goto LAB_0063ec55;
  uVar7 = FUN_00421980(param_2);
  uVar7 = uVar7 & 0xffff;
  if (uVar7 < 0xc) {
    if (uVar7 == 0xb) {
      *(undefined1 *)(param_1 + 0x38) = 5;
      goto LAB_0063ec55;
    }
    switch(uVar7) {
    default:
      goto switchD_0063eb9d_caseD_0;
    case 2:
switchD_0063eb9d_caseD_2:
      *(undefined1 *)(param_1 + 0x38) = 2;
      break;
    case 3:
switchD_0063eb9d_caseD_3:
      *(undefined1 *)(param_1 + 0x38) = 3;
      break;
    case 4:
    case 5:
switchD_0063eb9d_caseD_4:
      *(undefined1 *)(param_1 + 0x38) = 6;
      break;
    case 6:
      *(undefined1 *)(param_1 + 0x38) = 8;
      break;
    case 7:
      *(undefined1 *)(param_1 + 0x38) = 0xb;
      break;
    case 8:
switchD_0063eb9d_caseD_8:
      if (*(char *)(param_1 + 0x38) != '\x17') {
        *(undefined1 *)(param_1 + 0x38) = 1;
      }
    }
  }
  else {
    if (uVar7 < 0x14) {
      if (uVar7 == 0x13) goto switchD_0063eb9d_caseD_4;
      if (uVar7 - 0x10 < 2) goto switchD_0063eb9d_caseD_2;
      if (uVar7 - 0x10 == 2) goto switchD_0063eb9d_caseD_3;
    }
    else {
      if (uVar7 == 0x14) {
        *(undefined1 *)(param_1 + 0x38) = 0x19;
        goto LAB_0063ec55;
      }
      if (uVar7 == 0x100) goto switchD_0063eb9d_caseD_8;
    }
switchD_0063eb9d_caseD_0:
    sVar4 = FUN_00421980(param_2);
    sVar5 = FUN_0062925c();
    if (sVar4 == sVar5) {
      *(undefined1 *)(param_1 + 0x38) = 0x24;
    }
    else {
      sVar4 = FUN_00421980(param_2);
      sVar5 = FUN_0062a350();
      if (sVar4 == sVar5) {
        *(undefined1 *)(param_1 + 0x38) = 0x25;
      }
      else {
        *(undefined1 *)(param_1 + 0x38) = 0;
      }
    }
  }
LAB_0063ec55:
  FUN_0041b874(param_1 + 0x18,param_2);
  return;
}

