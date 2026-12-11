// rea decompile_all
// name: FUN_00451df8
// address: 0x451df8
// body: available
// range: 0x451df8-0x451f59 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x451e13 (push 0x451f5a followed by fs-segment stack chaining); handler 0x451f5a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00451df8(int *param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  UINT format;
  LPCSTR lpchText;
  HDC hdc;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  tagRECT *lprc;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  tagRECT local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = 0;
  puStack_34 = &LAB_00451f5a;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  (**(code **)(*param_1 + 0x44))(param_1,&local_1c);
  if (*(char *)((int)param_1 + 0x212) != '\0') {
    FUN_00451dc0();
    FUN_00450f00(param_1[0x82],&local_1c,local_8,param_1[0x85],local_c);
  }
  FUN_00450f00(param_1[0x82],&local_1c,param_1[0x1c],param_1[0x86],param_1[0x1c]);
  if (*(char *)((int)param_1 + 0x211) != '\0') {
    FUN_00451dc0();
    FUN_00450f00(param_1[0x82],&local_1c,local_8,param_1[0x85],local_c);
  }
  iVar1 = param_1[0x82];
  FUN_0044238c();
  cVar3 = FUN_00442494();
  if (cVar3 != '\0') {
    cVar3 = FUN_00461d1c(param_1);
    if (cVar3 != '\0') goto LAB_00451ec9;
  }
  FUN_0043652c(*(undefined4 *)(iVar1 + 0x14),param_1[0x1c]);
  FUN_00436904(iVar1,&local_1c);
LAB_00451ec9:
  FUN_00436648(*(undefined4 *)(iVar1 + 0x14),1);
  FUN_00436dcc(iVar1,param_1[0x1a]);
  iVar4 = FUN_00436d28(iVar1,&LAB_00451f70);
  uVar5 = (local_1c.bottom + local_1c.top) - iVar4;
  local_1c.top = (int)uVar5 >> 1;
  if (local_1c.top < 0) {
    local_1c.top = local_1c.top + (uint)((uVar5 & 1) != 0);
  }
  local_1c.bottom = iVar4 + local_1c.top;
  format = FUN_0045c4bc(param_1,*(uint *)(&DAT_00776b04 + (uint)*(byte *)(param_1 + 0x88) * 4) |
                                0x44);
  lprc = &local_1c;
  iVar4 = -1;
  FUN_0045a1b0(param_1,&local_20);
  lpchText = (LPCSTR)FUN_0040579c(local_20);
  hdc = (HDC)FUN_00436ed0(iVar1);
  DrawTextA(hdc,lpchText,iVar4,lprc,format);
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00451f61;
  puStack_34 = (undefined1 *)0x451f59;
  FUN_004052dc(&local_20,uStack_38,puVar2);
  return;
}

