// rea decompile_all
// name: FUN_006ae1b4
// address: 0x6ae1b4
// body: available
// range: 0x6ae1b4-0x6ae2a1 inclusive
// range: 0x6ae2ac-0x6ae2ec inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae1e6 (push 0x6ae2ed followed by fs-segment stack chaining); handler 0x6ae2ed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae1f4 (push 0x6ae2a2 followed by fs-segment stack chaining); handler 0x6ae2a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ae1b4(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [28];
  undefined4 local_28;
  int *local_c;
  undefined4 local_8;
  
  local_4c = 0;
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_5c = (undefined1 *)0x6ae1db;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_60 = &LAB_006ae2ed;
  puStack_64 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_64;
  uVar3 = 1;
  puStack_6c = &LAB_006ae2a2;
  iStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_70;
  puStack_68 = local_44 + 0x40;
  puStack_5c = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCAcceptTask_006ae338,
               s_http___mc_qzone_qq_com_cgi_bin_c_006ae304);
  local_28 = 1;
  puVar4 = &local_8;
  FUN_0069a0c4(param_1,0x3e,local_44,puVar4,1);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_006ae34c,&local_4c);
  FUN_00405cb0(local_4c,&DAT_006ae35c);
  if (!(bool)uVar3) goto LAB_006ae298;
  iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_task_taskId_006ae364);
  if (extraout_EDX == 0) {
    if (iVar2 == 0) {
LAB_006ae276:
      iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_task_taskFlag_006ae380);
      if (extraout_EDX_00 == 0) {
        if (iVar2 == 0) goto LAB_006ae298;
      }
      else if (extraout_EDX_00 < 1) goto LAB_006ae298;
    }
  }
  else if (extraout_EDX < 1) goto LAB_006ae276;
  FUN_006ae39c(param_1);
LAB_006ae298:
  iVar2 = iStack_70;
  *in_FS_OFFSET = (int)puVar4;
  iStack_70 = 0x6ae2b4;
  FUN_00407300(&local_c,puVar4,iVar2);
  puVar1 = puStack_64;
  *in_FS_OFFSET = (int)puStack_6c;
  puStack_64 = &LAB_006ae2f4;
  puStack_68 = (undefined1 *)0x6ae2ce;
  FUN_00405a00(&local_4c,2,puVar1);
  puStack_68 = (undefined1 *)0x6ae2dc;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6ae2e4;
  FUN_00407300(&local_c);
  puStack_68 = (undefined1 *)0x6ae2ec;
  FUN_004052dc(&local_8);
  return;
}

