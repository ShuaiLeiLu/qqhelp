// rea decompile_all
// name: FUN_0053eebc
// address: 0x53eebc
// body: available
// range: 0x53eebc-0x53f0f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053eebc(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)(param_4 + -4);
  *(undefined1 *)(param_4 + -5) = 0;
  iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(param_4 + -0xc) + 0xc4) + 0x38),param_1);
  *puVar4 = *(undefined4 *)(iVar2 + 0xd0);
  *(undefined4 *)(*(int *)*puVar4 + 4) = 0xffffffff;
  iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(param_4 + -0xc) + 0xc4) + 0x38),param_1);
  if (*(int *)(iVar2 + 0xa0) != 0) {
    iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(param_4 + -0xc) + 0xc4) + 0x38),param_1);
    FUN_00405330(*(int *)*puVar4 + 8,*(undefined4 *)(iVar2 + 0xa0));
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
    iVar2 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)*puVar4 + 8));
    *(int *)(*(int *)*puVar4 + 4) = iVar2;
    if (-1 < iVar2) {
      *(undefined1 *)(param_4 + -5) = 1;
    }
  }
  if (*(char *)(param_4 + -5) == '\0') {
    iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(param_4 + -0xc) + 0xc4) + 0x38),param_1);
    cVar1 = *(char *)(iVar2 + 0x30);
    if (cVar1 == '\0') {
      FUN_00405330(*(int *)*puVar4 + 8,s_TB_BTN_0053f0fc);
      uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
      uVar3 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)*puVar4 + 8));
      *(undefined4 *)(*(int *)*puVar4 + 4) = uVar3;
    }
    else if (cVar1 == '\x01') {
      FUN_00405330(*(int *)*puVar4 + 8,s_TB_MENUBTN_0053f10c);
      uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
      uVar3 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)*puVar4 + 8));
      *(undefined4 *)(*(int *)*puVar4 + 4) = uVar3;
    }
    else if (cVar1 == '\x02') {
      FUN_00405330(*(int *)*puVar4 + 8,s_TB_TAB_0053f120);
      uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
      uVar3 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)*puVar4 + 8));
      *(undefined4 *)(*(int *)*puVar4 + 4) = uVar3;
    }
  }
  *(bool *)(param_4 + -5) = -1 < *(int *)(*(int *)*puVar4 + 4);
  if (*(char *)(param_4 + -5) == '\0') {
    iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(param_4 + -0xc) + 0xc4) + 0x38),param_1);
    if (*(char *)(iVar2 + 0x30) == '\0') {
      FUN_00405330(*(int *)*puVar4 + 8,s_TOOLBUTTON_0053f130);
      uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
      uVar3 = FUN_00566eac(uVar3,*(undefined4 *)(*(int *)*puVar4 + 8));
      *(undefined4 *)(*(int *)*puVar4 + 4) = uVar3;
    }
    else if (*(char *)(iVar2 + 0x30) == '\x02') {
      FUN_00405330(*(int *)*puVar4 + 8,s_TABTOP_0053f144);
      iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0xc0));
      *(undefined4 *)(*(int *)*puVar4 + 4) = *(undefined4 *)(iVar2 + 0x78bc);
    }
  }
  return;
}

