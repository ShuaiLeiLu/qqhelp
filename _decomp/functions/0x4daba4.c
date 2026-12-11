// rea decompile_all
// name: FUN_004daba4
// address: 0x4daba4
// body: available
// range: 0x4daba4-0x4daccc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004daba4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  undefined1 local_3c [16];
  undefined1 local_2c [8];
  undefined4 local_24;
  undefined1 local_1c [4];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  int local_8;
  
  local_c = (int)(short)param_4;
  sVar2 = FUN_00408b00(param_4);
  local_8 = (int)sVar2;
  if (*(char *)(*(int *)(param_1 + 0x7c) + 0x24) != '\0') {
    FUN_004d7c10(param_1,param_2,local_1c);
  }
  if (*(char *)(*(int *)(param_1 + 0x80) + 0x24) != '\0') {
    FUN_004d7cb0(param_1,param_2,local_2c);
  }
  if ((*(char *)(*(int *)(param_1 + 0x7c) + 0x24) != '\0') &&
     (cVar1 = FUN_00407b88(local_1c,&local_c), cVar1 != '\0')) {
    cVar1 = FUN_004d7e08(*(undefined4 *)(param_1 + 0x7c));
    if (cVar1 == '\0') {
      return 0;
    }
    return 6;
  }
  if ((*(char *)(*(int *)(param_1 + 0x80) + 0x24) != '\0') &&
     (cVar1 = FUN_00407b88(local_2c,&local_c), cVar1 != '\0')) {
    cVar1 = FUN_004d7e08(*(undefined4 *)(param_1 + 0x80));
    if (cVar1 == '\0') {
      return 0;
    }
    return 7;
  }
  FUN_00407b64(local_14,local_18,local_24,local_3c,local_10);
  cVar1 = FUN_004d7d4c(param_1,param_2,local_3c);
  if (cVar1 != '\0') {
    FUN_00407b64(local_14,local_18,local_24,local_3c,local_10);
    cVar1 = FUN_00407b88(local_3c,&local_c);
    if (cVar1 != '\0') {
      return 0x11;
    }
  }
  uVar3 = FUN_004e5c34(param_1,param_2,0x84,&param_4,param_3);
  return uVar3;
}

