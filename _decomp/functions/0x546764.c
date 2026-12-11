// rea decompile_all
// name: FUN_00546764
// address: 0x546764
// body: available
// range: 0x546764-0x54685b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00546764(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined1 auStack_1c [16];
  
  if ((((*(int *)(param_1 + 0x264) == 0) || ((*(byte *)(param_1 + 0x1c) & 1) != 0)) ||
      ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 1) != 0)) ||
     ((*(short *)(param_2 + 4) != 1 && (*(short *)(param_2 + 4) != 2)))) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  else {
    puVar3 = auStack_1c;
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    if ((*(int *)(param_1 + 0x240) != 0) && (*(short *)(param_2 + 4) == 1)) {
      if (*(int *)(param_2 + 8) == 0) {
        FUN_0054839c(*(int *)(param_1 + 0x240),0);
      }
      else {
        iVar1 = FUN_00534910(*(int *)(param_2 + 8),*(undefined4 *)PTR_DAT_007870d0);
        if (iVar1 == 0) {
          FUN_0054839c(*(undefined4 *)(param_1 + 0x240),0);
        }
        else {
          FUN_00547e28(*(undefined4 *)(param_1 + 0x240),iVar1);
        }
      }
    }
    uVar4 = 0;
    uVar2 = FUN_00408bc8(0,0x24);
    FUN_0055a8c8(0xa100,uVar2,1,puVar3,uVar4);
    FUN_0051cb88(*(undefined4 *)(param_1 + 0x264),auStack_1c);
    if (*(char *)(param_1 + 0x68) != '\0') {
      FUN_004d6f10(*(undefined4 *)(param_1 + 0x23c),1);
    }
  }
  return;
}

