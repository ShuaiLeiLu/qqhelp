// rea decompile_all
// name: FUN_006f81d8
// address: 0x6f81d8
// body: available
// range: 0x6f81d8-0x6f82f9 inclusive
// range: 0x6f8304-0x6f8327 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8201 (push 0x6f8328 followed by fs-segment stack chaining); handler 0x6f8328 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f820f (push 0x6f82fa followed by fs-segment stack chaining); handler 0x6f82fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f81d8(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar4;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  undefined4 *in_stack_ffffff7c;
  int iStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 auStack_3c [56];
  
  local_58 = 0;
  puStack_68 = (undefined1 *)0x6f81f6;
  FUN_00405e38(local_54,PTR_DAT_006cc4e0);
  puStack_6c = &LAB_006f8328;
  puStack_70 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_70;
  puStack_78 = &LAB_006f82fa;
  iStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_7c;
  if (param_1 == DAT_0078dc08) {
    puStack_74 = auStack_3c + 0x38;
    puStack_68 = auStack_3c + 0x38;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SetVIPOutPut_006f837c,
                 s_http___nc_qzone_qq_com_cgi_bin_q_006f8340);
    local_4c = 0;
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xa0));
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        fVar4 = in_ST0;
        if ((((*(char *)(*(int *)(param_1 + 0xa0) + 0x18 + iVar3 * 0x68) != '\0') &&
             (0 < *(int *)(*(int *)(param_1 + 0xa0) + 4 + iVar3 * 0x68))) &&
            (*(char *)(*(int *)(param_1 + 0xa0) + 0x19 + iVar3 * 0x68) == '\x01')) &&
           ((double)_DAT_006f838c < *(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68))) {
          fVar4 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          FUN_006cee98(PTR_DAT_006cc754);
          if ((float10)*(double *)(*(int *)(param_1 + 0xa0) + 0x50 + iVar3 * 0x68) <= in_ST0) {
            in_stack_ffffff7c = &local_58;
            FUN_006ebda4(param_1,CONCAT22((short)((uint)*(int *)(param_1 + 0xa0) >> 0x10),0xb),
                         local_54,in_stack_ffffff7c,1);
            break;
          }
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
        in_ST0 = fVar4;
      } while (iVar2 != 0);
    }
    *in_FS_OFFSET = (int)in_stack_ffffff7c;
  }
  else {
    *in_FS_OFFSET = iStack_7c;
    puStack_68 = auStack_3c + 0x38;
  }
  puVar1 = puStack_70;
  *in_FS_OFFSET = (int)puStack_78;
  puStack_70 = &LAB_006f832f;
  puStack_74 = (undefined1 *)0x6f8319;
  FUN_004052dc(&local_58,puStack_78,puVar1);
  puStack_74 = (undefined1 *)0x6f8327;
  FUN_00405f08(local_54,PTR_DAT_006cc4e0);
  return;
}

