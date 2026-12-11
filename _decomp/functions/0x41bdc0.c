// rea decompile_all
// name: FUN_0041bdc0
// address: 0x41bdc0
// body: available
// range: 0x41bdc0-0x41be04 inclusive
// range: 0x41be59-0x41bfe8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041bdc0(undefined4 param_1,ushort *param_2,uint param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  
  uVar1 = *param_2;
  if (param_3 == uVar1) {
    FUN_0041b874(param_1,param_2);
    return;
  }
  if (uVar1 == 0x400c) {
    FUN_0041bdc0(param_1,*(undefined4 *)(param_2 + 4));
  }
  else {
    switch(param_3) {
    case 0:
      if ((*param_2 == 1) && ((char)PTR_LAB_00776108 != '\0')) {
        FUN_0041abfc(1,0);
      }
      else {
        FUN_0041b434(param_1);
      }
      break;
    case 1:
      FUN_0041b19c(param_1);
      break;
    case 2:
      uVar2 = FUN_0041c72c(param_2);
      FUN_0041fa44(param_1,uVar2);
      break;
    case 3:
      uVar2 = FUN_0041c184(param_2);
      FUN_0041f984(param_1,uVar2);
      break;
    case 4:
      FUN_0041daf0(param_2);
      FUN_0041fa90(param_1);
      break;
    case 5:
      FUN_0041d758(param_2);
      FUN_0041fab4(param_1);
      break;
    case 6:
      FUN_0041e430(param_2);
      FUN_0041fae0(param_1);
      break;
    case 7:
      FUN_0041dec8(param_2);
      FUN_0041fb0c(param_1);
      break;
    case 8:
      FUN_0041bba4(param_1,param_2);
      break;
    case 9:
      FUN_0041bc3c(param_1,param_2);
      break;
    default:
      if (param_3 == 0x100) {
        FUN_0041bbf0(param_1,param_2);
      }
      else if (param_3 == 0x101) {
        FUN_0041abfc(uVar1,0x101);
      }
      else {
        FUN_0041bd54(param_1,param_2);
      }
      break;
    case 0xb:
      uVar2 = FUN_0041d244(param_2);
      FUN_0041fb38(param_1,uVar2);
      break;
    case 0xd:
      FUN_0041bc88(param_1,param_2);
      break;
    case 0x10:
      uVar2 = FUN_0041c5d4(param_2);
      FUN_0041fa24(param_1,uVar2);
      break;
    case 0x11:
      uVar2 = FUN_0041c684(param_2);
      FUN_0041f9c4(param_1,uVar2);
      break;
    case 0x12:
      uVar2 = FUN_0041c824(param_2);
      FUN_0041f9e4(param_1,uVar2);
      break;
    case 0x13:
      uVar2 = FUN_0041c8fc(param_2);
      FUN_0041fa04(param_1,uVar2);
      break;
    case 0x14:
      FUN_0041cc48(param_2);
      FUN_0041fa64(param_1);
    }
  }
  return;
}

