// rea decompile_all
// name: FUN_006bcad0
// address: 0x6bcad0
// body: available
// range: 0x6bcad0-0x6bcbb7 inclusive
// range: 0x6bcbc2-0x6bcc02 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bcb02 (push 0x6bcc03 followed by fs-segment stack chaining); handler 0x6bcc03 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bcb10 (push 0x6bcbb8 followed by fs-segment stack chaining); handler 0x6bcbb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bcad0(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int *local_c;
  undefined4 local_8;
  
  local_4c = 0;
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_5c = (undefined1 *)0x6bcaf7;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_60 = &LAB_006bcc03;
  puStack_64 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_64;
  uVar4 = 1;
  puStack_6c = &LAB_006bcbb8;
  iStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_70;
  puStack_68 = local_44 + 0x40;
  puStack_5c = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCFreeSPHome_006bcc70,
               s_https___mc_qzone_qq_com_cgi_bin__006bcc1c);
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  puVar5 = &local_8;
  FUN_0069a0c4(param_1,0x12,local_44,puVar5,1);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_006bcc84,&local_4c);
  FUN_00405cb0(local_4c,&DAT_006bcc94);
  if ((bool)uVar4) {
    cVar3 = (**(code **)(*local_c + 0x2c))(local_c,u_free_006bcc9c);
    if (cVar3 != '\0') {
      *in_FS_OFFSET = (int)puVar5;
      goto LAB_006bcbca;
    }
    FUN_006bcca8(param_1);
  }
  iVar1 = iStack_70;
  *in_FS_OFFSET = (int)puVar5;
  iStack_70 = 0x6bcbca;
  FUN_00407300(&local_c,puVar5,iVar1);
LAB_006bcbca:
  puVar2 = puStack_64;
  *in_FS_OFFSET = (int)puStack_6c;
  puStack_64 = &LAB_006bcc0a;
  puStack_68 = (undefined1 *)0x6bcbe4;
  FUN_00405a00(&local_4c,2,puVar2);
  puStack_68 = (undefined1 *)0x6bcbf2;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6bcbfa;
  FUN_00407300(&local_c);
  puStack_68 = (undefined1 *)0x6bcc02;
  FUN_004052dc(&local_8);
  return;
}

