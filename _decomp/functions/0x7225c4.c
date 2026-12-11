// rea decompile_all
// name: FUN_007225c4
// address: 0x7225c4
// body: available
// range: 0x7225c4-0x722833 inclusive
// range: 0x722857-0x72288f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7225f7 (push 0x722890 followed by fs-segment stack chaining); handler 0x722890 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x722605 (push 0x722845 followed by fs-segment stack chaining); handler 0x722845 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x722659 (push 0x722834 followed by fs-segment stack chaining); handler 0x722834 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007225c4(int param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 *puVar7;
  int iStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  int iStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  int local_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x7225ec;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_00722890;
  local_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_84;
  puStack_8c = &LAB_00722845;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  if (*(int *)(local_8 + 0x44) == 0) {
    if (299 < *(uint *)(local_8 + 0x40)) {
LAB_0072262b:
      if (*(char *)(local_8 + 0x600) != '\0') {
        *in_FS_OFFSET = iStack_90;
        goto LAB_00722857;
      }
      *(undefined1 *)(local_8 + 0x600) = 1;
      puStack_98 = &LAB_00722834;
      iStack_9c = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_9c;
      bVar1 = 0;
      uVar6 = 1;
      puStack_94 = local_64 + 0x60;
      puStack_88 = local_64 + 0x60;
      puStack_7c = local_64 + 0x60;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMussleHome_007228ec,
                   s_http___nc_qzone_qq_com_cgi_bin_c_007228a8);
      local_5c = *(undefined4 *)(local_8 + 0x20);
      local_58 = *(undefined4 *)(local_8 + 0x24);
      local_54 = 0;
      local_50 = 0;
      puVar7 = &local_c;
      FUN_006ebda4(local_8,CONCAT22((short)((uint)local_58 >> 0x10),0xc6),local_64,puVar7,1);
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00722900,&local_6c);
      FUN_00405cb0(local_6c,&DAT_00722910);
      if (!(bool)uVar6) goto LAB_0072281c;
      (**(code **)(*local_10 + 0x34))(local_10,u_productCalcTime_00722918);
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(local_8 + 0x608) = (double)in_ST0;
      (**(code **)(*local_10 + 0x34))(local_10,u_productEndTime_0072293c);
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(local_8 + 0x610) = (double)in_ST1;
      uVar6 = (**(code **)(*local_10 + 0x2c))(local_10,u_isSick_00722960);
      *(undefined1 *)(local_8 + 0x620) = uVar6;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_pearl_00722974);
      if (extraout_EDX == 0) {
        if (iVar4 != 0) {
LAB_00722756:
          bVar1 = FUN_00722980(local_8);
        }
      }
      else if (0 < extraout_EDX) goto LAB_00722756;
      if (*(char *)(local_8 + 0x620) == '\0') {
        FUN_006cee98(PTR_DAT_006cc754);
        if ((float10)*(double *)(local_8 + 0x610) < in_ST2) {
          if (*(int *)(local_8 + 0x5f0) < 1) {
            uVar5 = FUN_007233b0(local_8,local_8 + 0x5f8);
            *(undefined4 *)(local_8 + 0x5f0) = uVar5;
          }
          cVar3 = FUN_00722ba4(local_8);
          if (cVar3 != '\0') {
            bVar2 = FUN_00722e08(local_8,*(undefined4 *)(local_8 + 0x5f8));
            bVar1 = bVar1 | bVar2;
          }
        }
      }
      else {
        if (*(int *)(local_8 + 0x5f4) < 1) {
          uVar5 = FUN_00723674(local_8,local_8 + 0x5fc);
          *(undefined4 *)(local_8 + 0x5f4) = uVar5;
        }
        if (0 < *(int *)(local_8 + 0x5f4)) {
          bVar2 = FUN_00723074(local_8,*(undefined4 *)(local_8 + 0x5fc));
          bVar1 = bVar1 | bVar2;
        }
      }
      if (bVar1 != 0) {
        FUN_007225c4(local_8);
      }
LAB_0072281c:
      *in_FS_OFFSET = (int)puVar7;
      *(undefined1 *)(local_8 + 0x600) = 0;
      return;
    }
  }
  else if (-1 < *(int *)(local_8 + 0x44)) goto LAB_0072262b;
  *in_FS_OFFSET = iStack_90;
LAB_00722857:
  *in_FS_OFFSET = local_84;
  puStack_7c = &LAB_00722897;
  puStack_80 = (undefined1 *)0x722871;
  puStack_88 = local_64 + 0x60;
  FUN_00405a00(&local_6c,2,local_64 + 0x60);
  puStack_80 = (undefined1 *)0x72287f;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x722887;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x72288f;
  FUN_004052dc(&local_c);
  return;
}

