// rea decompile_all
// name: FUN_00421078
// address: 0x421078
// body: available
// range: 0x421078-0x4210c8 inclusive
// range: 0x4210f5-0x421201 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00421078(undefined2 *param_1,undefined2 *param_2,undefined4 param_3)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar2 = FUN_004202d0(*param_1);
  bVar1 = (&DAT_0077611c)[uVar2 & 0xffff];
  uVar2 = FUN_004202d0(*param_2);
  uVar5 = CONCAT31((int3)((uVar2 & 0xffff) >> 8),(&DAT_0077611c)[uVar2 & 0xffff]);
  switch((&DAT_007761d4)[(uint)(byte)(&DAT_0077611c)[uVar2 & 0xffff] + (uint)bVar1 * 0xb]) {
  case 0:
    FUN_0041ac98();
    uVar5 = 1;
    break;
  case 1:
    uVar5 = FUN_00420e44(bVar1,uVar5);
    break;
  case 2:
    uVar5 = FUN_00420e58(bVar1,uVar5,param_3);
    break;
  case 3:
    uVar5 = FUN_0041c184(param_2);
    uVar3 = FUN_0041c184(param_1);
    uVar5 = FUN_00420f40(uVar3,uVar5);
    break;
  case 4:
    FUN_0041d758(param_1);
    FUN_0041d758(param_2);
    uVar5 = FUN_00420f90();
    break;
  case 5:
    FUN_0041e430(param_1);
    FUN_0041e430(param_2);
    uVar5 = FUN_00420fe0();
    break;
  case 6:
    uVar5 = FUN_0042100c(param_1,param_2);
    break;
  case 7:
    uVar2 = FUN_0041d244(param_2);
    uVar4 = FUN_0041d244(param_1);
    uVar5 = FUN_00420f40(uVar4 & 0x7f,uVar2 & 0x7f);
    break;
  case 8:
    FUN_0041dec8(param_1);
    FUN_0041dec8(param_2);
    uVar5 = FUN_00420fb8();
    break;
  case 9:
    FUN_0041cc48(param_1);
    FUN_0041cc48(param_2);
    uVar5 = FUN_00420f54();
    break;
  case 10:
    uVar5 = FUN_00420d70(param_1,param_2,param_3);
    break;
  default:
    FUN_0041ac98();
    uVar5 = 1;
  }
  return uVar5;
}

