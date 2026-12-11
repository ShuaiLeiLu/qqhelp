// rea decompile_all
// name: FUN_006f1f20
// address: 0x6f1f20
// body: available
// range: 0x6f1f20-0x6f2050 inclusive
// range: 0x6f205b-0x6f2083 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1f4c (push 0x6f2084 followed by fs-segment stack chaining); handler 0x6f2084 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f1f5a (push 0x6f2051 followed by fs-segment stack chaining); handler 0x6f2051 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f1f20(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar4;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c [56];
  
  local_5c = 0;
  local_58 = 0;
  puStack_6c = (undefined1 *)0x6f1f41;
  FUN_00405e38(local_54,PTR_DAT_006cc4e0);
  puStack_70 = &LAB_006f2084;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  puStack_7c = &LAB_006f2051;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_78 = local_3c + 0x38;
  puStack_6c = local_3c + 0x38;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SetOutPut_006f20f0,
               s_http___nc__s_qq_com_cgi_bin_cgi__006f209c);
  local_4c = *(undefined4 *)(param_1 + 0x20);
  local_48 = *(undefined4 *)(param_1 + 0x24);
  local_44 = *(undefined4 *)(param_1 + 0x28);
  local_40 = *(undefined4 *)(param_1 + 0x2c);
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      fVar4 = in_ST0;
      if ((((*(char *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar3 * 0x68) == '\0') &&
           (0 < *(int *)(*(int *)(param_1 + 0xa0) + 4 + iVar3 * 0x68))) &&
          (*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68) == '\x01')) &&
         ((double)_DAT_006f20fc < *(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68))) {
        fVar4 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        FUN_006cee98(PTR_DAT_006cc754);
        if ((float10)*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) < in_ST0) {
          FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0xa0) + iVar3 * 0x68),&local_58);
          FUN_00405374(local_3c,local_58);
          FUN_006ebda4(param_1,CONCAT22(extraout_var,6),local_54,&local_5c,1);
        }
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
      in_ST0 = fVar4;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_6c;
  *in_FS_OFFSET = uStack_80;
  *in_FS_OFFSET = uStack_74;
  puStack_6c = &LAB_006f208b;
  puStack_70 = (undefined1 *)0x6f2075;
  FUN_00405300(&local_5c,2,puVar1);
  puStack_70 = (undefined1 *)0x6f2083;
  FUN_00405f08(local_54,PTR_DAT_006cc4e0);
  return;
}

