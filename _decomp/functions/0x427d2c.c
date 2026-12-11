// rea decompile_all
// name: FUN_00427d2c
// address: 0x427d2c
// body: available
// range: 0x427d2c-0x427e2a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x427d7b (push 0x427e2b followed by fs-segment stack chaining); handler 0x427e2b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00427d2c(int param_1,char param_2,int param_3,char param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_ECX;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_10;
  undefined1 auStack_c [8];
  
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x427d41;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  puStack_30 = (undefined1 *)0x427d54;
  FUN_0040437c(param_1,0);
  puStack_30 = (undefined1 *)0x427d60;
  uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 4) = uVar3;
  puStack_30 = (undefined1 *)0x427d70;
  FUN_00427c18(DAT_0078ac10);
  puStack_34 = &LAB_00427e2b;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_10 = param_3;
  if (param_3 == 0) {
    local_10 = *(int *)(DAT_0078ac10 + 0x20);
  }
  iVar5 = *(int *)(*(int *)(DAT_0078ac10 + 4) + 8);
  puStack_30 = auStack_c + 8;
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    puStack_30 = auStack_c + 8;
    do {
      uVar3 = FUN_00428d5c(*(undefined4 *)(DAT_0078ac10 + 4),iVar6);
      cVar2 = FUN_00427754(uVar3,local_10);
      if (cVar2 != '\0') {
        FUN_00428b94(*(undefined4 *)(param_1 + 4),uVar3);
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if ((param_4 != '\0') && (iVar5 = *(int *)(*(int *)(DAT_0078ac10 + 4) + 8), -1 < iVar5 + -1)) {
    iVar6 = 0;
    do {
      iVar4 = FUN_00428d5c(*(undefined4 *)(DAT_0078ac10 + 4),iVar6);
      if (*(char *)(iVar4 + 0x10) != '\0') {
        FUN_00428b94(*(undefined4 *)(param_1 + 4),iVar4);
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00427e32;
  puStack_34 = (undefined1 *)0x427e2a;
  FUN_00427cd0(DAT_0078ac10,uStack_38,puVar1);
  return;
}

