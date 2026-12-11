// rea decompile_all
// name: FUN_00591424
// address: 0x591424
// body: available
// range: 0x591424-0x5914f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00591424(int param_1,int param_2,int param_3,char *param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  ushort uVar5;
  
  iVar2 = 0;
  iVar3 = 0;
  if (0 < param_3) {
    do {
      uVar5 = *(ushort *)(param_1 + iVar2 * 2);
      bVar4 = (byte)uVar5;
      if (uVar5 < 0x80) {
        bVar1 = true;
        if (bVar4 == 0xd) {
          uVar5 = 10;
          *param_4 = '\x01';
        }
        else {
          if ((bVar4 == 10) && (*param_4 != '\0')) {
            bVar1 = false;
          }
          *param_4 = '\0';
        }
        if (bVar1) {
          *(char *)(param_2 + iVar3) = (char)uVar5;
          iVar3 = iVar3 + 1;
        }
      }
      else if (uVar5 < 0x800) {
        *(byte *)(param_2 + iVar3) = (byte)(uVar5 >> 6) | 0xc0;
        *(byte *)(param_2 + iVar3 + 1) = bVar4 & 0x3f | 0x80;
        iVar3 = iVar3 + 2;
      }
      else {
        *(byte *)(param_2 + iVar3) = (byte)(uVar5 >> 0xc) | 0xe0;
        *(byte *)(param_2 + iVar3 + 1) = (byte)(uVar5 >> 6) & 0x3f | 0x80;
        *(byte *)(param_2 + iVar3 + 2) = bVar4 & 0x3f | 0x80;
        iVar3 = iVar3 + 3;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_3);
  }
  return iVar3;
}

