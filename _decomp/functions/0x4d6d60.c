// rea decompile_all
// name: FUN_004d6d60
// address: 0x4d6d60
// body: available
// range: 0x4d6d60-0x4d6e55 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4d6d85 (push 0x4d6e56 followed by fs-segment stack chaining); handler 0x4d6e56 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d6d60(int param_1,int *param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 local_20 [28];
  
  puStack_2c = (undefined1 *)0x4d6d7a;
  FUN_00405e38(local_20,PTR_DAT_004d4a90);
  puStack_30 = &LAB_004d6e56;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = local_20 + 0x1c;
  if ((((*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 1) == 0) &&
      (puStack_2c = local_20 + 0x1c, (*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 8) == 0)) &&
     (puStack_2c = local_20 + 0x1c, (*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 0x10) == 0)) {
    puStack_2c = local_20 + 0x1c;
    cVar1 = FUN_0056e41c(param_1,0);
    if (cVar1 == '\0') {
      if (*param_2 != 0) {
        FUN_00414340(param_2);
      }
      if (DAT_0078cb7c != (code *)0x0) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
        (*DAT_0078cb7c)();
      }
    }
    else {
      if (DAT_0078cb78 != (code *)0x0) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
        (*DAT_0078cb78)();
      }
      if ((*param_2 != 0) && (*(char *)(*param_2 + 0x68) != '\0')) {
        FUN_00414340(param_2);
      }
      if (*param_2 == 0) {
        iVar4 = param_1;
        uVar2 = FUN_0056d940(param_1);
        puVar6 = local_20;
        uVar5 = 1;
        uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
        iVar4 = FUN_004e5c98(PTR_PTR_004d53fc,1,uVar3,uVar5,puVar6,uVar2,iVar4);
        *param_2 = iVar4;
      }
    }
  }
  puVar6 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004d6e5d;
  puStack_30 = (undefined1 *)0x4d6e55;
  FUN_00405f08(local_20,PTR_DAT_004d4a90,puVar6);
  return;
}

