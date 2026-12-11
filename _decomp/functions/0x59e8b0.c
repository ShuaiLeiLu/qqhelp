// rea decompile_all
// name: FUN_0059e8b0
// address: 0x59e8b0
// body: available
// range: 0x59e8b0-0x59ea83 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0059e8b0(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  cVar1 = FUN_0059acd4();
  if (cVar1 == '\0') {
    FUN_0059ace0();
  }
  DAT_0077f768 = FUN_0059accc();
  iVar2 = FUN_00597548(DAT_0077f768,s_getaddrinfo_0059ea8c);
  if (iVar2 == 0) {
    DAT_0077f764 = FUN_0041440c(s_Wship6_dll_0059eaa0,0x8000);
    DAT_0077f768 = DAT_0077f764;
    iVar2 = FUN_00597548(DAT_0077f764,s_getaddrinfo_0059ea8c);
  }
  if (((iVar2 == 0) || (iVar3 = FUN_00597548(DAT_0077f768,s_getnameinfo_0059eab4), iVar3 == 0)) ||
     (iVar4 = FUN_00597548(DAT_0077f768,s_freeaddrinfo_0059eac8), iVar4 == 0)) {
    FUN_0059ddec();
    DAT_0077f760 = 1;
    DAT_0077f730 = FUN_0059e268;
    DAT_0077f72c = &LAB_0059e614;
    DAT_0077f728 = &LAB_0059e2c0;
    return;
  }
  DAT_0077f728 = (undefined1 *)iVar2;
  DAT_0077f72c = (undefined1 *)iVar3;
  DAT_0077f730 = (code *)iVar4;
  _DAT_0077f734 = FUN_00597548(DAT_0077f768,s_inet_pton_0059eae0);
  _DAT_0077f738 = FUN_00597548(DAT_0077f768,s_inet_ntop_0059eaf4);
  _DAT_0077f73c = FUN_00597548(DAT_0077f768,s_GetAddrInfoExA_0059eb08);
  _DAT_0077f740 = FUN_00597548(DAT_0077f768,s_SetAddrInfoExA_0059eb20);
  _DAT_0077f744 = FUN_00597548(DAT_0077f768,s_FreeAddrInfoEx_0059eb38);
  DAT_0077f76c = FUN_0041440c(s_Fwpuclnt_dll_0059eb50,0x8000);
  if (DAT_0077f76c == 0) {
    return;
  }
  _DAT_0077f748 = FUN_00597548(DAT_0077f76c,s_WSASetSocketSecurity_0059eb68);
  _DAT_0077f758 = FUN_00597548(DAT_0077f76c,s_WSAQuerySocketSecurity_0059eb88);
  _DAT_0077f74c = FUN_00597548(DAT_0077f76c,s_WSASetSocketPeerTargetName_0059eba8);
  _DAT_0077f750 = FUN_00597548(DAT_0077f76c,s_WSADeleteSocketPeerTargetName_0059ebcc);
  _DAT_0077f754 = FUN_00597548(DAT_0077f76c,s_WSAImpersonateSocketPeer_0059ebf4);
  _DAT_0077f75c = FUN_00597548(DAT_0077f76c,s_WSARevertImpersonation_0059ec18);
  return;
}

