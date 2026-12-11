// rea decompile_all
// name: FUN_004ee348
// address: 0x4ee348
// body: available
// range: 0x4ee348-0x4ee415 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004ee348(int param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_30 [8];
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  iVar2 = FUN_0043e858(*(undefined4 *)(param_1 + 0x54));
  if (iVar2 < 2) {
    iVar2 = 1;
  }
  else {
    FUN_004ee1a0(param_1,param_2,auStack_30);
    FUN_004ee2d4(param_1,&local_20);
    uVar3 = FUN_0055aa54(auStack_30,0);
    uVar4 = FUN_0055aa68(auStack_30,0);
    cVar1 = FUN_004ee418(param_1);
    iVar6 = (int)uVar4 >> 1;
    if (cVar1 == '\0') {
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar4 & 1) != 0);
      }
      iVar2 = (iVar6 + local_24) / (int)uVar4;
    }
    else {
      iVar5 = (int)uVar3 >> 1;
      if (cVar1 == '\x02') {
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar3 & 1) != 0);
        }
        iVar2 = (iVar5 + local_28) / (int)uVar3;
      }
      else if (cVar1 == '\x03') {
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((uVar3 & 1) != 0);
        }
        iVar2 = (iVar2 - ((local_28 - local_20) + iVar5) / (int)uVar3) + 1;
      }
      else {
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar4 & 1) != 0);
        }
        iVar2 = (iVar2 - ((local_24 - local_1c) + iVar6) / (int)uVar4) + 1;
      }
    }
  }
  return iVar2;
}

