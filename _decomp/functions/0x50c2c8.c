// rea decompile_all
// name: FUN_0050c2c8
// address: 0x50c2c8
// body: available
// range: 0x50c2c8-0x50c58a inclusive
// range: 0x50c59f-0x50c6a3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined3 FUN_0050c2c8(undefined4 param_1,uint param_2)

{
  float fVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined1 local_78 [2];
  undefined1 uStack_76;
  
  local_78[1] = (undefined1)(param_2 >> 8);
  uStack_76 = (undefined1)(param_2 >> 0x10);
  uVar5 = FUN_0043db50(uStack_76,local_78[1]);
  iVar6 = FUN_0043db50(uVar5,param_2 & 0xff);
  uVar5 = FUN_0043da8c(uStack_76,local_78[1]);
  iVar7 = FUN_0043da8c(uVar5,param_2 & 0xff);
  if (iVar6 == 0) {
    fVar1 = 0.0;
  }
  else {
    fVar1 = (float)(iVar6 - iVar7) / (float)iVar6;
  }
  FUN_00403500();
  FUN_0040649c();
  if (fVar1 == _DAT_0050c6a4) {
    uVar2 = FUN_00403500();
    _local_78 = CONCAT12(uVar2,SUB42(param_2,0));
  }
  else {
    uVar5 = FUN_00403500();
    FUN_0043dad4();
    FUN_0043db98();
    FUN_0043dad4();
    FUN_0043db98();
    FUN_0043dad4();
    FUN_0043db98();
    switch(uVar5) {
    case 0:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
      break;
    case 1:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
      break;
    case 2:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
      break;
    case 3:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
      break;
    case 4:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
      break;
    default:
      uVar2 = FUN_00403500();
      uVar3 = FUN_00403500();
      uVar4 = FUN_00403500();
      _local_78 = CONCAT21(CONCAT11(uVar2,uVar3),uVar4);
    }
  }
  return _local_78;
}

