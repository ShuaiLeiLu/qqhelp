// rea decompile_all
// name: FUN_006c8aac
// address: 0x6c8aac
// body: available
// range: 0x6c8aac-0x6c8c34 inclusive
// range: 0x6c8c3c-0x6c8c45 inclusive
// range: 0x6c8c50-0x6c8c7d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8ad2 (push 0x6c8c7e followed by fs-segment stack chaining); handler 0x6c8c7e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8ae0 (push 0x6c8c46 followed by fs-segment stack chaining); handler 0x6c8c46 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8b43 (push 0x6c8c35 followed by fs-segment stack chaining); handler 0x6c8c35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c8aac(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  int *local_2c;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (int *)0x0;
  local_30 = 0;
  local_10 = 0;
  local_c = 0;
  puStack_44 = &LAB_006c8c7e;
  local_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_48;
  puStack_50 = &LAB_006c8c46;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_58 = (undefined1 *)0x6c8aef;
  FUN_00625d78(param_1,u_about_blank_006c8c90);
  while( true ) {
    puStack_58 = (undefined1 *)0x6c8b09;
    uVar4 = FUN_00622670(param_1,0xfffffdf3);
    if (3 < uVar4) break;
    puStack_58 = (undefined1 *)0x6c8afd;
    FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
  }
  puStack_58 = (undefined1 *)0x6c8b1d;
  FUN_006225d8(param_1,0xcb,&local_c);
  puVar2 = puStack_40;
  if (local_c == 0) {
    *in_FS_OFFSET = uStack_54;
    *in_FS_OFFSET = local_48;
    puStack_40 = &LAB_006c8c85;
    puStack_44 = (undefined1 *)0x6c8c65;
    FUN_00407300(&local_30,local_48,puVar2);
    puStack_44 = (undefined1 *)0x6c8c6d;
    FUN_00407300(&local_2c);
    puStack_44 = (undefined1 *)0x6c8c75;
    FUN_004052dc(&local_10);
    puStack_44 = (undefined1 *)0x6c8c7d;
    FUN_00407300(&local_c);
    return;
  }
  puStack_58 = (undefined1 *)0x6c8b35;
  local_8 = (int *)FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  puStack_5c = &LAB_006c8c35;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042c5a0(local_8,s_<script>_006c8cb0);
  FUN_0042c5a0(local_8,*(undefined4 *)(param_2 + 4));
  FUN_0042c5a0(local_8,s_<_script>_006c8cc4);
  local_28 = *(undefined4 *)(param_4 + -4);
  local_24 = 0xb;
  local_20 = *(undefined4 *)(param_4 + -8);
  local_1c = 0xb;
  local_18 = *(undefined4 *)(param_4 + 0xc);
  local_14 = 0xb;
  FUN_0040e878(s_<script>document_write_getEncryp_006c8cd8,&local_28,2,&local_10);
  FUN_0042c5a0(local_8,local_10);
  (**(code **)(*local_8 + 0x14))(local_8,0,0);
  iVar5 = FUN_00432dd0(PTR_PTR_00426cc4,1,local_8,0);
  if (iVar5 != 0) {
    iVar5 = iVar5 + 0x14;
  }
  FUN_006225d8(param_1,0xcb,&local_30,iVar5);
  FUN_00407344(&local_2c,local_30,&DAT_006c8d18);
  piVar3 = local_2c;
  (**(code **)(*local_2c + 0x14))();
  while( true ) {
    uVar4 = FUN_00622670(param_1,0xfffffdf3);
    uVar1 = uStack_60;
    if (3 < uVar4) break;
    FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
  }
  *in_FS_OFFSET = piVar3;
  uStack_60 = 0x6c8c3c;
  FUN_004043ac(local_8,piVar3,uVar1);
  return;
}

