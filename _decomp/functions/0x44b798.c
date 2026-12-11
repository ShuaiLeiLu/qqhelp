// rea decompile_all
// name: FUN_0044b798
// address: 0x44b798
// body: available
// range: 0x44b798-0x44b8a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044b798(int *param_1,int *param_2)

{
  char cVar1;
  COLORREF CVar2;
  int iVar3;
  
  if ((((*(byte *)(param_1 + 7) & 0x10) == 0) &&
      (((*param_2 == 0x201 || (*param_2 == 0x203)) && (cVar1 = FUN_0045a938(param_1), cVar1 == '\0')
       ))) && (*(char *)((int)param_1 + 0x5d) == '\x01')) {
    cVar1 = FUN_0045e464(param_1,param_2);
    if (cVar1 == '\0') {
      *(ushort *)(param_1 + 0x15) = DAT_0044b8a4 | *(ushort *)(param_1 + 0x15);
      (**(code **)(*param_1 + -0x14))(param_1,param_2);
      return;
    }
    return;
  }
  iVar3 = *param_2;
  if (iVar3 == 5) {
    if ((char)param_1[0x97] != '\0') {
      (**(code **)(*param_1 + -0x10))(param_1,param_2);
      return;
    }
  }
  else if (iVar3 == 0x102) {
    cVar1 = FUN_0045fae8(param_1,param_2);
    if (cVar1 != '\0') {
      return;
    }
    if ((((short)param_2[1] == 0xd) || ((short)param_2[1] == 0x1b)) &&
       (cVar1 = FUN_0044b1ac(param_1), cVar1 != '\0')) {
      FUN_0044b1d0(param_1,0);
      return;
    }
  }
  else if (iVar3 - 0x132U < 7) {
    CVar2 = FUN_004358a0(*(undefined4 *)(param_1[0x1a] + 0x18));
    SetTextColor((HDC)param_2[1],CVar2);
    FUN_00436524(param_1[0x5c]);
    CVar2 = FUN_004358a0();
    SetBkColor((HDC)param_2[1],CVar2);
    iVar3 = FUN_00436560(param_1[0x5c]);
    param_2[3] = iVar3;
    return;
  }
  FUN_0045e4f8(param_1,param_2);
  return;
}

