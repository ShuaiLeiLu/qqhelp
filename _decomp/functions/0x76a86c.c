// rea decompile_all
// name: FUN_0076a86c
// address: 0x76a86c
// body: available
// range: 0x76a86c-0x76ab01 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76a89a (push 0x76ab60 followed by fs-segment stack chaining); handler 0x76ab60 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76a8a8 (push 0x76ab13 followed by fs-segment stack chaining); handler 0x76ab13 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76a9a1 (push 0x76ab02 followed by fs-segment stack chaining); handler 0x76ab02 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076a86c(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined4 *puStack_80;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50 [2];
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  undefined4 *local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  int local_8;
  
  puStack_68 = (undefined1 *)(local_50 + 0x13);
  puStack_74 = (undefined1 *)(local_50 + 0x13);
  local_58 = 0;
  local_54 = 0;
  local_28 = 0;
  local_44 = 0;
  local_48 = 0;
  local_14 = 0;
  local_c = 0;
  puStack_6c = &LAB_0076ab60;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  puStack_78 = &LAB_0076ab13;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  puStack_80 = &local_14;
  local_24 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1f0);
  local_20 = 0;
  local_1c = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 500);
  local_18 = 0;
  puStack_84 = (undefined1 *)0x76a8e9;
  local_8 = param_1;
  FUN_0040e878(s__d__d_0076ab78,&local_24,1);
  puStack_80 = (undefined4 *)0x76a8fa;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x69c),local_14);
  puStack_80 = &local_28;
  local_40 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1f8);
  local_3c = 0;
  local_38 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x1fc);
  local_34 = 0;
  puStack_84 = (undefined1 *)0x76a935;
  FUN_0040d0a8(local_40,&local_48);
  puStack_84 = (undefined1 *)0x76a940;
  FUN_00405b74(&local_44,local_48);
  puStack_84 = (undefined1 *)0x76a94f;
  local_50[0] = (**(code **)(**(int **)PTR_DAT_00786708 + 0x34))(*(int **)PTR_DAT_00786708,local_44)
  ;
  local_30 = local_50;
  local_2c = 0x10;
  puStack_84 = (undefined1 *)0x76a971;
  FUN_0040e878(s__d__d__d__0076ab88,&local_40,2);
  puStack_80 = (undefined4 *)0x76a982;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x6a8),local_28);
  puStack_80 = (undefined4 *)0x76a996;
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x6ac) + 0x22c));
  puStack_84 = &LAB_0076ab02;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_80 = local_50 + 0x13;
  (**(code **)(**(int **)(local_8 + 0x6ac) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x664));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_10 = iVar2;
    do {
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x6ac) + 0x22c));
      FUN_00496048(iVar2,*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + iVar3 * 0x38);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + iVar3 * 0x38),
                   &local_54);
      FUN_00495f98(iVar2,local_54);
      FUN_004052dc(&local_c);
      if (5 < *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + iVar3 * 0x38)) {
        if (*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + 0x29 + iVar3 * 0x38) == '\0') {
          FUN_00405374(&local_c,&DAT_0076abac);
        }
        else {
          FUN_00405374(&local_c,&DAT_0076ab9c);
        }
      }
      FUN_004055e8(&local_58,local_c,
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + 8 + iVar3 * 0x38));
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_58);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                (*(int **)(iVar2 + 8),
                 *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x664) + 0xc + iVar3 * 0x38));
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      iVar3 = iVar3 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x6ac),1);
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = (undefined4 *)&LAB_0076ab09;
  puStack_84 = (undefined1 *)0x76ab01;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x6ac) + 0x22c),uStack_88,puVar1);
  return;
}

