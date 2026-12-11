// rea decompile_all
// name: FUN_004199a8
// address: 0x4199a8
// body: available
// range: 0x4199a8-0x419a69 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_004199a8(void)

{
  int iVar1;
  HANDLE hProcess;
  code *pcVar2;
  SIZE_T dwSize;
  DWORD local_44;
  DWORD local_40;
  undefined1 local_3c [14];
  code *pcStack_2e;
  code *pcStack_28;
  code *pcStack_1d;
  code *pcStack_e;
  code *pcStack_9;
  
  VirtualProtect(FUN_00403188,0x100,0x40,&local_40);
  if (FUN_00403188 != (code)0xe9) {
    if (CONCAT11(FUN_00403188,FUN_00403188) == 0x25ff) {
      FUN_00403188 = (code)0xe9;
      FUN_00403188 = DAT_0078ab40 + -0x40318d;
    }
    else {
      (*DAT_0078ab40)(DAT_0078ab40,local_3c,0x38);
      pcVar2 = DAT_0078ab40 + -0x403188;
      pcStack_2e = pcStack_2e + (int)pcVar2;
      pcStack_28 = pcStack_28 + (int)pcVar2;
      pcStack_1d = pcStack_1d + (int)pcVar2;
      pcStack_e = pcStack_e + (int)pcVar2;
      pcStack_9 = pcStack_9 + (int)pcVar2;
      iVar1 = 0;
      do {
        FUN_00403188[iVar1] = (code)local_3c[iVar1];
        iVar1 = iVar1 + 1;
      } while (iVar1 != 0x38);
    }
  }
  VirtualProtect(FUN_00403188,0x100,local_40,&local_44);
  dwSize = 0x38;
  pcVar2 = FUN_00403188;
  hProcess = GetCurrentProcess();
  FlushInstructionCache(hProcess,pcVar2,dwSize);
  return;
}

