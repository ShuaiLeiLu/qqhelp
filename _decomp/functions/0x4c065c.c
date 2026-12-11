// rea decompile_all
// name: FUN_004c065c
// address: 0x4c065c
// body: available
// range: 0x4c065c-0x4c06f1 inclusive
// range: 0x4c0726-0x4c09bf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_004c065c(int param_1)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  
  *(undefined4 *)(param_1 + 0x138) = 0;
  *(undefined4 *)(param_1 + 0x13c) = 0;
  if ((byte)(*(char *)(param_1 + 0x130) - 1U) < 3 != (byte)(*(char *)(param_1 + 0x131) - 1U) < 2) {
    FUN_004c12f8(param_1,s_Conversion_between_indexed_and_n_004c09c8);
  }
  cVar1 = *(char *)(param_1 + 0x130);
  if (((cVar1 == '\x03') || (cVar1 == '\x05')) || (cVar1 == '\a')) {
    *(byte *)(param_1 + 0x140) = *(byte *)(param_1 + 0x140) | 1;
  }
  else {
    *(byte *)(param_1 + 0x140) = *(byte *)(param_1 + 0x140) & 0xfe;
  }
  cVar1 = *(char *)(param_1 + 0x131);
  if (((cVar1 == '\x03') || (cVar1 == '\x05')) || (cVar1 == '\a')) {
    *(byte *)(param_1 + 0x141) = *(byte *)(param_1 + 0x141) | 1;
  }
  else {
    *(byte *)(param_1 + 0x141) = *(byte *)(param_1 + 0x141) & 0xfe;
  }
  bVar2 = *(byte *)(param_1 + 0x130);
  switch(bVar2) {
  case 1:
    bVar2 = *(byte *)(param_1 + 5);
    if ((bVar2 == 0x10) && (*(char *)(param_1 + 6) == '\x10')) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bdc80;
    }
    else if (bVar2 == 0x10) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bdd34;
    }
    else if (*(char *)(param_1 + 6) == '\x10') {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bde5c;
    }
    else {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004bdaec;
    }
    break;
  case 2:
    if ((*(char *)(param_1 + 5) == '\x10') || (*(char *)(param_1 + 6) == '\x10')) {
      if ((7 < *(byte *)(param_1 + 5)) && (7 < *(byte *)(param_1 + 6))) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(code **)(param_1 + 0x138) = FUN_004bd8e8;
      }
    }
    else {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004bdaec;
    }
    break;
  case 3:
    if ((*(char *)(param_1 + 5) == '\b') || (bVar2 = *(char *)(param_1 + 5) - 0x10, bVar2 == 0)) {
      bVar2 = 0;
      if ((*(char *)(param_1 + 6) == '\b') || (bVar2 = *(char *)(param_1 + 6) - 0x10, bVar2 == 0)) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(code **)(param_1 + 0x138) = FUN_004bd8e8;
      }
    }
    break;
  case 4:
  case 5:
    cVar1 = *(char *)(param_1 + 0x131);
    if (cVar1 == '\x04') {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004be788;
      bVar2 = 0;
    }
    else if (cVar1 == '\x05') {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004be788;
      bVar2 = 0;
    }
    else if (cVar1 == '\x06') {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bdf58;
      bVar2 = 0;
    }
    else {
      bVar2 = cVar1 - 7;
      if (bVar2 == 0) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(code **)(param_1 + 0x138) = FUN_004bdf58;
      }
    }
    break;
  case 6:
  case 7:
    cVar1 = *(char *)(param_1 + 0x131);
    bVar2 = cVar1 - 6;
    if ((byte)(cVar1 - 4U) < 2) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004baae0;
    }
    else {
      bVar3 = bVar2 < 2;
      bVar2 = cVar1 - 8;
      if (bVar3) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(undefined1 **)(param_1 + 0x138) = &LAB_004ba2b0;
      }
    }
    break;
  case 8:
    bVar2 = *(byte *)(param_1 + 0x131);
    break;
  case 9:
    cVar1 = *(char *)(param_1 + 0x131);
    bVar2 = cVar1 - 6;
    if ((byte)(cVar1 - 4U) < 2) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bd35c;
    }
    else {
      bVar3 = bVar2 < 2;
      bVar2 = cVar1 - 8;
      if (bVar3) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(undefined1 **)(param_1 + 0x138) = &LAB_004bcdd0;
      }
    }
    break;
  case 10:
    cVar1 = *(char *)(param_1 + 0x131);
    bVar2 = cVar1 - 6;
    if ((byte)(cVar1 - 4U) < 2) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(undefined1 **)(param_1 + 0x138) = &LAB_004bc070;
    }
    else {
      bVar3 = bVar2 < 2;
      bVar2 = cVar1 - 8;
      if (bVar3) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(undefined1 **)(param_1 + 0x138) = &LAB_004bb310;
      }
    }
    break;
  case 0xb:
    FUN_004c03f8(param_1);
    cVar1 = *(char *)(param_1 + 0x131);
    bVar2 = cVar1 - 6;
    if ((byte)(cVar1 - 4U) < 2) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bfee8;
    }
    else {
      bVar3 = bVar2 < 2;
      bVar2 = cVar1 - 8;
      if (bVar3) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(undefined1 **)(param_1 + 0x138) = &LAB_004bf9d8;
      }
    }
    break;
  case 0xc:
    FUN_004c03f8(param_1);
    cVar1 = *(char *)(param_1 + 0x131);
    bVar2 = cVar1 - 6;
    if ((byte)(cVar1 - 4U) < 2) {
      *(int *)(param_1 + 0x13c) = param_1;
      *(code **)(param_1 + 0x138) = FUN_004bf4c8;
    }
    else {
      bVar3 = bVar2 < 2;
      bVar2 = cVar1 - 8;
      if (bVar3) {
        *(int *)(param_1 + 0x13c) = param_1;
        *(undefined1 **)(param_1 + 0x138) = &LAB_004befb8;
      }
    }
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return bVar2;
}

