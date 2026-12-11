// rea decompile_all
// name: FUN_00704d7c
// address: 0x704d7c
// body: available
// range: 0x704d7c-0x7050cd inclusive
// range: 0x7050d8-0x705128 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704db8 (push 0x705129 followed by fs-segment stack chaining); handler 0x705129 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704dc6 (push 0x7050ce followed by fs-segment stack chaining); handler 0x7050ce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00704d7c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined2 extraout_var;
  int extraout_EDX_05;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_44;
  undefined4 local_40;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_88 = (undefined1 *)0x704dad;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_00705129;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_98 = &LAB_007050ce;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_94 = local_64 + 0x60;
  puStack_88 = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenBlackLand_0070513c);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_9c;
    goto LAB_007050e0;
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenBlackLand_007051a0,
               s_http___farm__s_qq_com_cgi_bin_cg_00705160);
  iVar7 = 0;
  if ((int)DAT_0078dc08[0x19] < 0x28) {
    *in_FS_OFFSET = uStack_9c;
    goto LAB_007050e0;
  }
  iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      if (*(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68) == 2) {
        iVar7 = iVar7 + 1;
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar3 = FUN_00406858(DAT_0078dc08[0x28]);
  if (iVar7 == iVar3) {
    *in_FS_OFFSET = uStack_9c;
    goto LAB_007050e0;
  }
  iVar3 = 0;
  iVar7 = FUN_00406858(DAT_0078dc08[0x28]);
  if (-1 < iVar7 + -1) {
    iVar6 = 0;
    do {
      if (*(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68) == 1) {
        iVar3 = iVar3 + 1;
      }
      iVar6 = iVar6 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  if (iVar3 == 0) {
    *in_FS_OFFSET = uStack_9c;
    goto LAB_007050e0;
  }
  local_44 = 0;
  local_40 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_006ebda4(local_8,0x102,local_64,&local_c,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  iVar7 = (**(code **)(*local_10 + 0x34))(local_10,u_code_007051b4);
  if ((extraout_EDX == 0) && (iVar7 == 1)) {
    iVar7 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_007051c4);
    if ((extraout_EDX_00 == 0 && iVar7 == 0x15180) ||
       (iVar7 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_007051c4),
       extraout_EDX_01 == 0 && iVar7 == 0)) {
      uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_level_0070521c);
      iVar7 = (int)*(uint *)(local_8 + 100) >> 0x1f;
      if (iVar7 == extraout_EDX_02) {
        if (uVar4 <= *(uint *)(local_8 + 100)) {
LAB_00704fa6:
          uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_money_0070522c);
          if (extraout_EDX_03 == *(int *)(local_8 + 0x34)) {
            if (uVar4 <= *(uint *)(local_8 + 0x30)) {
LAB_00704fcc:
              uVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_place_0070523c);
              iVar7 = (int)*(uint *)PTR_DAT_00787210 >> 0x1f;
              if (iVar7 == extraout_EDX_04) {
                if (uVar4 < *(uint *)PTR_DAT_00787210) {
LAB_00704ff6:
                  local_44 = 1;
                  local_40 = 0;
                  FUN_006ebda4(local_8,0x102,local_64,&local_c,1);
                  FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0x102),local_64,local_10);
                  iVar7 = *(int *)(local_8 + 0x34);
                  uVar4 = *(uint *)(local_8 + 0x30);
                  uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_money_0070522c);
                  *(uint *)(local_8 + 0x30) = uVar4 - uVar5;
                  *(uint *)(local_8 + 0x34) = (iVar7 - extraout_EDX_05) - (uint)(uVar4 < uVar5);
                  (**(code **)*DAT_0078dc08)(DAT_0078dc08,0);
                  goto LAB_007050c4;
                }
              }
              else if (extraout_EDX_04 < iVar7) goto LAB_00704ff6;
            }
          }
          else if (extraout_EDX_03 <= *(int *)(local_8 + 0x34)) goto LAB_00704fcc;
        }
      }
      else if (extraout_EDX_02 <= iVar7) goto LAB_00704fa6;
      (**(code **)(*local_10 + 0x4c))(local_10,u_level_0070521c,&local_74,&DAT_0070524c);
      (**(code **)(*local_10 + 0x4c))
                (local_10,u_money_0070522c,&local_78,&LAB_00705278,&DAT_0070526c,local_74);
      FUN_00405c68(&local_70,5);
      FUN_00405564(&local_6c,local_70);
      FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
    }
    else {
      FUN_006d28f8(PTR_DAT_006cc754,&DAT_007051d4,0xff0000);
    }
  }
LAB_007050c4:
  puVar1 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = (undefined1 *)0x7050e0;
  FUN_00407300(&local_10,uStack_9c,puVar1);
LAB_007050e0:
  puVar1 = puStack_88;
  *in_FS_OFFSET = uStack_90;
  puStack_88 = &LAB_00705130;
  puStack_8c = (undefined1 *)0x7050fa;
  FUN_00405a00(&local_78,3,puVar1);
  puStack_8c = (undefined1 *)0x705102;
  FUN_004052dc(&local_6c);
  puStack_8c = (undefined1 *)0x70510a;
  FUN_004059e8(&local_68);
  puStack_8c = (undefined1 *)0x705118;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x705120;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x705128;
  FUN_004052dc(&local_c);
  return;
}

