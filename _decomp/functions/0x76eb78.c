// rea decompile_all
// name: FUN_0076eb78
// address: 0x76eb78
// body: available
// range: 0x76eb78-0x76ed5d inclusive
// range: 0x76efc7-0x76efd7 inclusive
// range: 0x76efe2-0x76f009 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76ebac (push 0x76f00a followed by fs-segment stack chaining); handler 0x76f00a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76ebba (push 0x76efd8 followed by fs-segment stack chaining); handler 0x76efd8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76ec6e (push 0x76ed5e followed by fs-segment stack chaining); handler 0x76ed5e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076eb78(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_74 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_80 = (undefined1 *)((int)register0x00000010 + -4);
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  puStack_6c = &LAB_0076f00a;
  local_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_70;
  puStack_78 = &LAB_0076efd8;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  local_8 = param_1;
  if (param_2 != *(int *)PTR_DAT_0078692c) {
    puStack_84 = (undefined1 *)0x76efcd;
    FUN_0076eb10();
    puVar1 = puStack_68;
    *in_FS_OFFSET = uStack_7c;
    *in_FS_OFFSET = local_70;
    puStack_68 = &LAB_0076f011;
    puStack_6c = (undefined1 *)0x76effc;
    FUN_00405300(&local_40,3,puVar1);
    puStack_6c = (undefined1 *)0x76f009;
    FUN_00405300(&local_24,6);
    return;
  }
  puStack_80 = (undefined1 *)0x76ebdf;
  puStack_74 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x31c),&local_10);
  puStack_80 = (undefined1 *)0x76ebf0;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x734),local_10);
  puStack_80 = (undefined1 *)0x76ec05;
  FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x318),&local_14);
  puStack_80 = (undefined1 *)0x76ec18;
  FUN_0045a1e0(*(undefined4 *)(DAT_0078dc64 + 0x748),local_14);
  puStack_80 = (undefined1 *)0x76ec2d;
  FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x324),&local_18);
  puStack_80 = (undefined1 *)0x76ec3e;
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x75c),local_18);
  puStack_80 = (undefined1 *)0x76ec4f;
  (**(code **)(**(int **)(local_8 + 0x73c) + 0xd8))();
  puStack_80 = (undefined1 *)0x76ec63;
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x73c) + 0x22c));
  puStack_84 = &LAB_0076ed5e;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  puStack_80 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x334));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_c = iVar2;
    do {
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x73c) + 0x22c));
      FUN_0040d0a8(iVar3 + 1,&local_1c);
      FUN_00495f98(iVar2,local_1c);
      FUN_00496048(iVar2,*(int *)(*(int *)PTR_DAT_0078692c + 0x334) + iVar3 * 0x18);
      if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x334) + 4 + iVar3 * 0x18) < 1) {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&DAT_0076f020);
      }
      else {
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                  (*(int **)(iVar2 + 8),
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x334) + 8 + iVar3 * 0x18));
      }
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
      iVar3 = iVar3 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x73c),0);
  puVar1 = puStack_80;
  *in_FS_OFFSET = uStack_88;
  puStack_80 = &LAB_0076ed65;
  puStack_84 = (undefined1 *)0x76ed5d;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x73c) + 0x22c),uStack_88,puVar1);
  return;
}

