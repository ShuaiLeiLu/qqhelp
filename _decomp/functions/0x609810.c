// rea decompile_all
// name: FUN_00609810
// address: 0x609810
// body: available
// range: 0x609810-0x6098b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00609810(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  
  uVar6 = 0;
  iVar3 = FUN_00608a28(param_1,param_2,param_3,param_3);
  cVar1 = *(char *)(iVar3 + 0x45d);
  if (cVar1 == '\0') {
    uVar2 = *(undefined1 *)(param_1 + 0x15);
    uVar6 = FUN_00408b74(uVar2,uVar2,uVar2);
  }
  else if (cVar1 == '\x02') {
    uVar6 = FUN_00408b74(*(undefined1 *)(param_1 + 0x16),*(undefined1 *)(param_1 + 0x18),
                         *(undefined1 *)(param_1 + 0x1a));
  }
  else if (cVar1 == '\x03') {
    uVar4 = FUN_006089d0(*(undefined4 *)(*(int *)(iVar3 + 0xc) + 0x138),PTR_PTR_00607d6c);
    uVar4 = FUN_00404568(uVar4,PTR_PTR_00607d6c);
    iVar3 = *(int *)(param_1 + 8);
    if (-1 < iVar3 + -1) {
      iVar7 = 0;
      do {
        if (*(char *)(param_1 + 0x15 + iVar7) == '\0') {
          uVar5 = FUN_0060bb30(uVar4,iVar7);
          uVar6 = FUN_00408b74(uVar5 >> 0x10 & 0xff,uVar5 >> 8 & 0xff,uVar5 & 0xff);
          return uVar6;
        }
        iVar7 = iVar7 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  return uVar6;
}

