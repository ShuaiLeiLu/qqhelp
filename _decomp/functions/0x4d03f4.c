// rea decompile_all
// name: FUN_004d03f4
// address: 0x4d03f4
// body: available
// range: 0x4d03f4-0x4d04e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d0414 (push 0x4d04e4 followed by fs-segment stack chaining); handler 0x4d04e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d03f4(int param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  LPCSTR lpchText;
  HDC hdc;
  uint format;
  undefined4 *in_FS_OFFSET;
  tagRECT *ptVar5;
  undefined4 uVar6;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  tagRECT local_14;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  puStack_30 = &LAB_004d04e4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  uVar6 = 0;
  ptVar5 = &local_14;
  uVar2 = FUN_004cea08(param_1,param_2,0,ptVar5,0);
  FUN_00407b64(0,0,uVar2,ptVar5,uVar6);
  uVar3 = FUN_0051cb74(param_1,*(undefined1 *)(param_1 + 0x280));
  format = uVar3 | 0x440;
  if (*(char *)(param_1 + 0x209) != '\0') {
    format = uVar3 | 0x450;
  }
  iVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x234) + 0x4c));
  (**(code **)(**(int **)(iVar4 + 0xc) + 8))(*(int **)(iVar4 + 0xc),*(undefined4 *)(param_1 + 0x68))
  ;
  ptVar5 = &local_14;
  FUN_0045a1b0(param_1,&local_18);
  iVar4 = FUN_0040559c(local_18);
  FUN_0045a1b0(param_1,&local_1c);
  lpchText = (LPCSTR)FUN_0040579c(local_1c);
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x234) + 0x4c));
  hdc = (HDC)FUN_00436ed0();
  DrawTextA(hdc,lpchText,iVar4,ptVar5,format);
  uVar2 = FUN_0055aa68(&local_14,0);
  param_2[1] = uVar2;
  uVar2 = FUN_0055aa54(&local_14,0);
  puVar1 = puStack_2c;
  *param_2 = uVar2;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004d04eb;
  puStack_30 = (undefined1 *)0x4d04e3;
  FUN_00405300(&local_1c,2,puVar1);
  return;
}

