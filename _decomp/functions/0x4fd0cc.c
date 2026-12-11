// rea decompile_all
// name: FUN_004fd0cc
// address: 0x4fd0cc
// body: available
// range: 0x4fd0cc-0x4fd42d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004fd0cc(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  char *pcVar6;
  
  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  uVar4 = *(undefined4 *)(iVar2 + 0x789c);
  uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  cVar1 = FUN_005606e4(uVar3,uVar4);
  if (cVar1 == '\0') {
    return;
  }
  iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  *(undefined4 *)(param_1 + 0xe4) = 8;
  *(undefined4 *)(param_1 + 0x10c) = 9;
  *(undefined4 *)(param_1 + 0x134) = 0x14;
  *(undefined4 *)(param_1 + 0x1b8) = 0xffffffff;
  if ((*(char *)(param_1 + 0x1a1) == '\x01') || (*(char *)(param_1 + 0x1a1) == '\x03')) {
    cVar1 = FUN_004fce04(param_1);
    if ((cVar1 == '\0') && (cVar1 = FUN_004fce18(param_1), cVar1 == '\0')) {
      pcVar6 = (char *)0x4fd186;
      iVar5 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICLOSEALONE_004fd460);
      *(int *)(param_1 + 0x114) = iVar5;
      if (iVar5 < 0) {
        pcVar6 = s_BICONCLOSE_004fd438;
        uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                             s_BICONCLOSE_004fd438);
        *(undefined4 *)(param_1 + 0x114) = uVar4;
      }
    }
    else {
      pcVar6 = (char *)0x4fd167;
      uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICONCLOSE_004fd438);
      *(undefined4 *)(param_1 + 0x114) = uVar4;
    }
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_BICONMIN_004fd478,pcVar6);
    *(undefined4 *)(param_1 + 0xc4) = uVar4;
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_BICONMAX_004fd48c);
    *(undefined4 *)(param_1 + 0xec) = uVar4;
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_BICONHELP_004fd4a0);
    *(undefined4 *)(param_1 + 0x13c) = uVar4;
    *(undefined1 *)(param_1 + 0xd8) = 1;
    *(undefined1 *)(param_1 + 0x100) = 1;
    *(undefined1 *)(param_1 + 0x128) = 1;
    *(undefined1 *)(param_1 + 0x150) = 1;
  }
  else {
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_SICONCLOSE_004fd4b4);
    *(undefined4 *)(param_1 + 0x114) = uVar4;
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_SICONMIN_004fd4c8);
    *(undefined4 *)(param_1 + 0xc4) = uVar4;
    uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_SICONMAX_004fd4dc);
    *(undefined4 *)(param_1 + 0xec) = uVar4;
    pcVar6 = (char *)0x4fd295;
    iVar5 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                         s_SICONHELP_004fd4f0);
    *(int *)(param_1 + 0x13c) = iVar5;
    if (iVar5 < 0) {
      pcVar6 = s_BICONHELP_004fd4a0;
      uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICONHELP_004fd4a0);
      *(undefined4 *)(param_1 + 0x13c) = uVar4;
    }
    *(undefined1 *)(param_1 + 0xd8) = 0;
    *(undefined1 *)(param_1 + 0x100) = 0;
    *(undefined1 *)(param_1 + 0x128) = 0;
    *(undefined1 *)(param_1 + 0x150) = 0;
    if (*(int *)(param_1 + 0x114) < 0) {
      cVar1 = FUN_004fce04(param_1);
      if ((cVar1 == '\0') && (cVar1 = FUN_004fce18(param_1), cVar1 == '\0')) {
        iVar5 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                             s_BICLOSEALONE_004fd460,pcVar6);
        *(int *)(param_1 + 0x114) = iVar5;
        if (iVar5 < 0) {
          uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                               s_BICONCLOSE_004fd438);
          *(undefined4 *)(param_1 + 0x114) = uVar4;
        }
      }
      else {
        uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                             s_BICONCLOSE_004fd438,pcVar6);
        *(undefined4 *)(param_1 + 0x114) = uVar4;
      }
      uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICONMIN_004fd478);
      *(undefined4 *)(param_1 + 0xc4) = uVar4;
      uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICONMAX_004fd48c);
      *(undefined4 *)(param_1 + 0xec) = uVar4;
      uVar4 = FUN_00566f04(iVar2,*(undefined4 *)(iVar2 + 0x789c),s_GLOBALINFO_004fd44c,
                           s_BICONHELP_004fd4a0);
      *(undefined4 *)(param_1 + 0x13c) = uVar4;
      *(undefined1 *)(param_1 + 0xd8) = 1;
      *(undefined1 *)(param_1 + 0x100) = 1;
      *(undefined1 *)(param_1 + 0x128) = 1;
      *(undefined1 *)(param_1 + 0x150) = 1;
    }
    FUN_00405330(param_1 + 0x1bc,s_DIALOGTITLE_004fd504);
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_00566eac(uVar4,*(undefined4 *)(param_1 + 0x1bc));
    *(undefined4 *)(param_1 + 0x1b8) = uVar4;
  }
  if (*(int *)(param_1 + 0x1b8) < 0) {
    FUN_00405330(param_1 + 0x1bc,s_FORMTITLE_004fd518);
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_00566eac(uVar4,*(undefined4 *)(param_1 + 0x1bc));
    *(undefined4 *)(param_1 + 0x1b8) = uVar4;
  }
  return;
}

