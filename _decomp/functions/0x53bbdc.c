// rea decompile_all
// name: FUN_0053bbdc
// address: 0x53bbdc
// body: available
// range: 0x53bbdc-0x53bd29 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053bbdc(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HDC hdcSrc;
  HDC hdc;
  int y;
  int y1;
  DWORD rop;
  undefined1 auStack_1c [4];
  int iStack_18;
  int local_14;
  
  uVar1 = FUN_0043b9c8(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
  FUN_0043c8ec(*(undefined4 *)(param_1 + 0x38),uVar1);
  uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar2 = FUN_00530800(uVar1,*(undefined4 *)(param_1 + 0x280),1);
  iVar3 = FUN_0053b784(param_1);
  FUN_0053d1fc(param_1,auStack_1c);
  (**(code **)(**(int **)(param_1 + 0x38) + 0x40))
            (*(int **)(param_1 + 0x38),iVar2 + iVar3 + 10 + local_14);
  uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar2 = FUN_00530854(uVar1,*(undefined4 *)(param_1 + 0x280),1);
  iVar3 = FUN_00532494(param_1,1);
  uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar4 = FUN_00530800(uVar1,*(undefined4 *)(param_1 + 0x280),0);
  iVar5 = FUN_0053a60c(param_1);
  FUN_0053d1fc(param_1,auStack_1c);
  (**(code **)(**(int **)(param_1 + 0x38) + 0x34))
            (*(int **)(param_1 + 0x38),iVar2 + iVar3 + iVar4 + iVar5 + iStack_18);
  rop = 0xcc0020;
  y1 = 0;
  iVar2 = (**(code **)(**(int **)(param_1 + 0x38) + 0x2c))();
  iVar3 = FUN_0053afd0(param_1);
  iVar2 = (iVar3 - iVar2) + -1;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar3 = FUN_00530854(uVar1,*(undefined4 *)(param_1 + 0x280),1);
  iVar4 = FUN_00532494(param_1,1);
  iVar3 = iVar3 + iVar4;
  uVar1 = (**(code **)(**(int **)(param_1 + 0x38) + 0x20))();
  iVar3 = FUN_0055a910(param_2,uVar1,iVar3);
  iVar4 = (**(code **)(**(int **)(param_1 + 0x38) + 0x2c))();
  y = 0;
  iVar5 = 0;
  FUN_0043b8dc(*(undefined4 *)(param_1 + 0x38));
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,iVar5,y,iVar4,iVar3,hdcSrc,iVar2,y1,rop);
  return;
}

