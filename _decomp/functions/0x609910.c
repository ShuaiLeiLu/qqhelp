// rea decompile_all
// name: FUN_00609910
// address: 0x609910
// body: available
// range: 0x609910-0x6099e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x609930 (push 0x6099e6 followed by fs-segment stack chaining); handler 0x6099e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00609910(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *in_FS_OFFSET;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_20 = &LAB_006099e6;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  local_8 = param_3;
  local_9 = FUN_00608c90(param_1,param_2,param_3);
  if (local_9 != '\0') {
    if (0x100 < param_4) {
      FUN_004077e0(PTR_PTR_00786d40,&local_10);
      FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_006076a8,local_10);
    }
    FUN_00403aac(param_1 + 0x15,0x100,0xff);
    FUN_00408b14(param_1 + 0x15,*(undefined4 *)(param_1 + 4),param_4);
    iVar3 = FUN_00608a28(param_1);
    cVar1 = *(char *)(iVar3 + 0x45d);
    if ((cVar1 == '\0') || (cVar1 == '\x02')) {
      *(undefined1 *)(param_1 + 0x14) = 1;
    }
    else if (cVar1 == '\x03') {
      iVar3 = 0;
      if (-1 < param_4 + -1) {
        iVar5 = 0;
        iVar4 = param_4;
        do {
          if (*(char *)(param_1 + 0x15 + iVar5) != -1) {
            iVar3 = iVar3 + 1;
          }
          iVar5 = iVar5 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      *(bool *)(param_1 + 0x14) = iVar3 == 1;
    }
  }
  puVar2 = puStack_20;
  *in_FS_OFFSET = param_4;
  puStack_20 = &LAB_006099ed;
  iStack_24 = 0x6099e5;
  FUN_004052dc(&local_10,param_4,puVar2);
  return;
}

