// rea decompile_all
// name: FUN_0053d57c
// address: 0x53d57c
// body: available
// range: 0x53d57c-0x53d675 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053d57c(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264));
  if (cVar1 != '\0') {
    uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    FUN_00530af4(uVar2,*(undefined1 *)(param_1 + 0x68),0);
  }
  FUN_0053b478(param_1);
  if (*(int *)(param_1 + 0x240) == 0) {
    FUN_0053b954(param_1);
  }
  if (*(int *)(param_1 + 0x26c) != 0) {
    FUN_00547738(*(int *)(param_1 + 0x26c),0);
  }
  pcVar7 = s_TITLEBUTTON_0053d680;
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar2 = *(undefined4 *)(iVar3 + 0x789c);
  uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  uVar2 = FUN_00566f04(uVar4,uVar2,s_GLOBALINFO_0053d694,pcVar7);
  iVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      iVar5 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),iVar6);
      if (*(char *)(iVar5 + 0xc) == '\0') {
        iVar5 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),iVar6);
        *(undefined4 *)(iVar5 + 0x3c) = 0xffffffff;
      }
      else {
        iVar5 = FUN_00547c0c(*(undefined4 *)(param_1 + 0x44),iVar6);
        *(undefined4 *)(iVar5 + 0x3c) = uVar2;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (*(int *)(param_1 + 600) != 0) {
    FUN_004c92f8();
  }
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x229) == '\x05') {
    *(undefined1 *)(param_1 + 0x84) = 0;
    FUN_0053af38(param_1,1);
  }
  return;
}

