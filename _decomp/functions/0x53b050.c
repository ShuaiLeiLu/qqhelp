// rea decompile_all
// name: FUN_0053b050
// address: 0x53b050
// body: available
// range: 0x53b050-0x53b322 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053b050(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char *pcVar6;
  
  *(bool *)(param_1 + 0x249) = (byte)(*(char *)(*(int *)(param_1 + 0x264) + 0x229) - 1U) < 2;
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar5 = *(undefined4 *)(iVar3 + 0x789c);
  uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  cVar2 = FUN_005606e4(uVar4,uVar5);
  if (cVar2 == '\0') {
    return;
  }
  *(undefined4 *)(param_1 + 0x11c) = 8;
  *(undefined4 *)(param_1 + 0x144) = 9;
  *(undefined4 *)(param_1 + 0x16c) = 0x14;
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  if (*(char *)(param_1 + 0x249) == '\0') {
    *(undefined4 *)(param_1 + 0x14c) = *(undefined4 *)(iVar3 + 0x7a24);
    *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(iVar3 + 0x7a30);
    *(undefined4 *)(param_1 + 0x124) = *(undefined4 *)(iVar3 + 0x7a28);
    iVar1 = *(int *)(iVar3 + 0x7a34);
    *(int *)(param_1 + 0x174) = iVar1;
    if (iVar1 < 0) {
      *(undefined4 *)(param_1 + 0x174) = *(undefined4 *)(iVar3 + 0x7a20);
    }
    *(undefined1 *)(param_1 + 0x110) = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(iVar3 + 0x7a1c);
    *(undefined4 *)(param_1 + 0x124) = *(undefined4 *)(iVar3 + 0x7a14);
    if ((*(int *)(param_1 + 0x26c) == 0) ||
       ((cVar2 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x48))(), cVar2 == '\0' &&
        (cVar2 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x4c))(), cVar2 == '\0')))) {
      iVar1 = *(int *)(iVar3 + 0x7a10);
      *(int *)(param_1 + 0x14c) = iVar1;
      if (iVar1 < 0) {
        *(undefined4 *)(param_1 + 0x14c) = *(undefined4 *)(iVar3 + 0x7a0c);
      }
    }
    else {
      *(undefined4 *)(param_1 + 0x14c) = *(undefined4 *)(iVar3 + 0x7a0c);
    }
    *(undefined4 *)(param_1 + 0x174) = *(undefined4 *)(iVar3 + 0x7a20);
    *(undefined1 *)(param_1 + 0x110) = 1;
  }
  *(undefined1 *)(param_1 + 0x138) = *(undefined1 *)(param_1 + 0x110);
  *(undefined1 *)(param_1 + 0x160) = *(undefined1 *)(param_1 + 0x110);
  *(undefined1 *)(param_1 + 0x188) = *(undefined1 *)(param_1 + 0x110);
  if (*(int *)(param_1 + 0x14c) < 0) {
    *(undefined4 *)(param_1 + 0x14c) = *(undefined4 *)(iVar3 + 0x7a0c);
    *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(iVar3 + 0x7a1c);
    *(undefined4 *)(param_1 + 0x124) = *(undefined4 *)(iVar3 + 0x7a14);
    *(undefined4 *)(param_1 + 0x174) = *(undefined4 *)(iVar3 + 0x7a20);
    *(undefined1 *)(param_1 + 0x110) = 1;
    *(undefined1 *)(param_1 + 0x138) = 1;
    *(undefined1 *)(param_1 + 0x160) = 1;
    *(undefined1 *)(param_1 + 0x188) = 1;
    if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
       ((*(byte *)(iVar3 + 0x1c) & 0x10) == 0)) {
      *(undefined4 *)(param_1 + 0x19c) = *(undefined4 *)(iVar3 + 0x7a1c);
      *(undefined4 *)(param_1 + 0x1c4) = *(undefined4 *)(iVar3 + 0x7a14);
      *(undefined4 *)(param_1 + 0x1ec) = *(undefined4 *)(iVar3 + 0x7a0c);
    }
    *(undefined1 *)(param_1 + 0x1b0) = 1;
    *(undefined1 *)(param_1 + 0x1d8) = 1;
    *(undefined1 *)(param_1 + 0x200) = 1;
  }
  else {
    if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
       ((*(byte *)(iVar3 + 0x1c) & 0x10) == 0)) {
      *(undefined4 *)(param_1 + 0x19c) = *(undefined4 *)(iVar3 + 0x7a30);
      *(undefined4 *)(param_1 + 0x1c4) = *(undefined4 *)(iVar3 + 0x7a28);
      *(undefined4 *)(param_1 + 0x1ec) = *(undefined4 *)(iVar3 + 0x7a24);
      *(undefined1 *)(param_1 + 0x1b0) = 0;
      *(undefined1 *)(param_1 + 0x1d8) = 0;
      *(undefined1 *)(param_1 + 0x200) = 0;
    }
    if (*(int *)(param_1 + 0x19c) < 0) {
      *(undefined4 *)(param_1 + 0x19c) = *(undefined4 *)(param_1 + 0xfc);
      *(undefined4 *)(param_1 + 0x1c4) = *(undefined4 *)(param_1 + 0x124);
      *(undefined4 *)(param_1 + 0x1ec) = *(undefined4 *)(param_1 + 0x14c);
      *(undefined1 *)(param_1 + 0x1b0) = 1;
      *(undefined1 *)(param_1 + 0x1d8) = 1;
      *(undefined1 *)(param_1 + 0x200) = 1;
    }
  }
  pcVar6 = s_TITLEBUTTON_0053b32c;
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar5 = *(undefined4 *)(iVar3 + 0x789c);
  uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar5 = FUN_00566f04(uVar4,uVar5,s_GLOBALINFO_0053b340,pcVar6);
  *(undefined4 *)(param_1 + 0x5c) = uVar5;
  return;
}

