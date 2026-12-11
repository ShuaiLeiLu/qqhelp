// rea decompile_all
// name: FUN_0041e430
// address: 0x41e430
// body: available
// range: 0x41e430-0x41e44b inclusive
// range: 0x41e4a0-0x41e650 inclusive
// range: 0x41e6a5-0x41e7f4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041e430(ushort *param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  char cVar2;
  undefined1 local_18 [20];
  
  uVar1 = *param_1;
  switch(uVar1) {
  case 0:
    break;
  case 1:
    if ((char)PTR_LAB_00776108 != '\0') {
      FUN_0041abfc(1,6);
    }
    break;
  case 2:
    break;
  case 3:
    break;
  case 4:
  case 5:
    FUN_0041e334(param_1);
    break;
  case 6:
    break;
  case 7:
    FUN_0041e334(param_1);
    break;
  case 8:
    FUN_0041e218(param_1);
    break;
  case 9:
  case 0xd:
    FUN_0041e334(param_1);
    break;
  default:
    if (uVar1 == 0x100) {
      FUN_0041e218(param_1);
    }
    else if ((ushort)(uVar1 - 0x101) == 0) {
      FUN_0041e380(param_1);
    }
    else if ((uVar1 & 0x4000) == 0) {
      cVar2 = FUN_0041e3e4(param_1,local_18);
      if (cVar2 == '\0') {
        FUN_0041e334(param_1);
      }
    }
    else {
      switch(uVar1 & 0xbfff) {
      default:
        FUN_0041e334(param_1);
        break;
      case 2:
        break;
      case 3:
        break;
      case 4:
      case 5:
        FUN_0041e334(param_1);
        break;
      case 6:
        break;
      case 7:
        FUN_0041e334(param_1);
        break;
      case 8:
        FUN_0041e218(param_1);
        break;
      case 0xb:
        break;
      case 0xc:
        FUN_0041e430(*(undefined4 *)(param_1 + 4));
        break;
      case 0x10:
        break;
      case 0x11:
        break;
      case 0x12:
        break;
      case 0x13:
        break;
      case 0x14:
        FUN_0041e2d4(param_1,uVar1 - 0x101,param_3,(double)**(longlong **)(param_1 + 4));
      }
    }
    break;
  case 0xb:
    break;
  case 0xc:
    FUN_0041e430(*(undefined4 *)(param_1 + 4));
    break;
  case 0x10:
    break;
  case 0x11:
    break;
  case 0x12:
    break;
  case 0x13:
    break;
  case 0x14:
    FUN_0041e2d4(param_1,uVar1,param_3,(double)*(longlong *)(param_1 + 4));
  }
  return;
}

