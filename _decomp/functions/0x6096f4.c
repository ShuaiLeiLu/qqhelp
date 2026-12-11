// rea decompile_all
// name: FUN_006096f4
// address: 0x6096f4
// body: available
// range: 0x6096f4-0x60980e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006096f4(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  int iVar4;
  byte bVar5;
  undefined4 local_10;
  
  local_10 = param_3;
  FUN_00403aac(param_1 + 0x15,0x100,0);
  *(undefined1 *)(param_1 + 0x14) = 1;
  iVar4 = FUN_00608a28(param_1);
  cVar2 = *(char *)(iVar4 + 0x45d);
  if (cVar2 == '\0') {
    FUN_00608a18(param_1,2);
    uVar1 = FUN_00408b90(param_2);
    uVar3 = FUN_00608350(uVar1);
    *(undefined2 *)(param_1 + 0x15) = uVar3;
  }
  else if (cVar2 == '\x02') {
    FUN_00608a18(param_1,6);
    uVar1 = FUN_00408b90(param_2);
    uVar3 = FUN_00608350(uVar1);
    *(undefined2 *)(param_1 + 0x15) = uVar3;
    uVar1 = FUN_00408b94(param_2);
    uVar3 = FUN_00608350(uVar1);
    *(undefined2 *)(param_1 + 0x17) = uVar3;
    uVar1 = FUN_00408b98(param_2);
    uVar3 = FUN_00608350(uVar1);
    *(undefined2 *)(param_1 + 0x19) = uVar3;
  }
  else if (cVar2 == '\x03') {
    uVar1 = FUN_00408b90(param_2);
    local_10._0_3_ = CONCAT12(uVar1,(undefined2)local_10);
    uVar1 = FUN_00408b94(param_2);
    local_10._0_2_ = CONCAT11(uVar1,(undefined1)local_10);
    uVar1 = FUN_00408b98(param_2);
    local_10 = CONCAT31(local_10._1_3_,uVar1);
    bVar5 = 0;
    do {
      cVar2 = FUN_0040c8e0(iVar4 + 0x45 + (uint)bVar5 * 4,&local_10,3);
      if (cVar2 != '\0') break;
      bVar5 = bVar5 + 1;
    } while (bVar5 != 0);
    FUN_00403aac(param_1 + 0x15,bVar5,0xff);
    FUN_00608a18(param_1,bVar5 + 1);
  }
  return;
}

