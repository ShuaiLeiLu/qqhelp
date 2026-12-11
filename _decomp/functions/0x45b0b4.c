// rea decompile_all
// name: FUN_0045b0b4
// address: 0x45b0b4
// body: available
// range: 0x45b0b4-0x45b146 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_0045b0b4(int param_1,undefined4 *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined1 auStack_1c [16];
  
  local_2c = *param_2;
  uStack_28 = param_2[1];
  uStack_24 = param_2[2];
  uStack_20 = param_2[3];
  if (*(int *)(param_1 + 0xa0) != 0) {
    cVar1 = FUN_004045b4(*(int *)(param_1 + 0xa0),0,param_1);
    if (cVar1 == '\0') {
      cVar1 = '\0';
      goto LAB_0045b0e8;
    }
  }
  cVar1 = '\x01';
LAB_0045b0e8:
  if (cVar1 != '\0') {
    iVar2 = FUN_0045bf40(param_1,&local_2c);
    if (iVar2 == 0) {
      FUN_004045b4(param_1,0,&local_2c);
    }
    else {
      uVar3 = FUN_00459bf8(iVar2);
      puVar5 = auStack_1c;
      uVar4 = FUN_00459bb4(iVar2);
      FUN_0042742c(0,0,uVar4,puVar5,uVar3);
      FUN_004045b4(param_1,iVar2,auStack_1c);
    }
  }
  return cVar1;
}

