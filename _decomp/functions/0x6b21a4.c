// rea decompile_all
// name: FUN_006b21a4
// address: 0x6b21a4
// body: available
// range: 0x6b21a4-0x6b2322 inclusive
// range: 0x6b232d-0x6b2378 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b21e0 (push 0x6b2379 followed by fs-segment stack chaining); handler 0x6b2379 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b21ee (push 0x6b2323 followed by fs-segment stack chaining); handler 0x6b2323 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b21a4(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int extraout_EDX;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  int iStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  int *local_60;
  int *local_5c;
  int *local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_60 = (int *)0x0;
  local_5c = (int *)0x0;
  local_58 = (int *)0x0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_70 = (undefined1 *)0x6b21d5;
  local_8 = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_74 = &LAB_006b2379;
  puStack_78 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_78;
  uVar6 = 1;
  puStack_80 = &LAB_006b2323;
  iStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_84;
  puStack_7c = local_4c + 0x48;
  puStack_70 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdBag_006b23d0,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b2390);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  puVar7 = &local_c;
  FUN_0069a0c4(local_8,0x2d,local_4c,puVar7,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006b23dc,&local_54);
  FUN_00405cb0(local_54,&DAT_006b23ec);
  if ((bool)uVar6) {
    iVar1 = (**(code **)(*local_10 + 0x5c))(local_10,&DAT_006b23f4);
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar5 = 0;
      do {
        uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&DAT_006b23f4);
        FUN_005ecadc(uVar2,iVar5,&local_58);
        iVar3 = (**(code **)(*local_58 + 0x34))(local_58,&DAT_006b2400);
        if (extraout_EDX == 0) {
          if (iVar3 != 0) {
LAB_006b22bd:
            uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&DAT_006b23f4);
            FUN_005ecadc(uVar2,iVar5,&local_5c);
            uVar2 = (**(code **)(*local_5c + 0x34))(local_5c,&DAT_006b2400);
            uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&DAT_006b23f4);
            FUN_005ecadc(uVar4,iVar5,&local_60);
            uVar4 = (**(code **)(*local_60 + 0x34))(local_60,&DAT_006b240c);
            FUN_006b1050(local_8,uVar4,uVar2);
          }
        }
        else if (0 < extraout_EDX) goto LAB_006b22bd;
        iVar5 = iVar5 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  *in_FS_OFFSET = (int)puVar7;
  *in_FS_OFFSET = (int)puStack_80;
  puStack_78 = &LAB_006b2380;
  puStack_7c = (undefined1 *)0x6b234d;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,3);
  puStack_7c = (undefined1 *)0x6b235a;
  FUN_00405a00(&local_54,2);
  puStack_7c = (undefined1 *)0x6b2368;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_7c = (undefined1 *)0x6b2370;
  FUN_00407300(&local_10);
  puStack_7c = (undefined1 *)0x6b2378;
  FUN_004052dc(&local_c);
  return;
}

