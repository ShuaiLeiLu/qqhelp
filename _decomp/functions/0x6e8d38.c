// rea decompile_all
// name: FUN_006e8d38
// address: 0x6e8d38
// body: available
// range: 0x6e8d38-0x6e9108 inclusive
// range: 0x6e9121-0x6e912a inclusive
// range: 0x6e9149-0x6e91bf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8d67 (push 0x6e9288 followed by fs-segment stack chaining); handler 0x6e9288 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8d75 (push 0x6e91d1 followed by fs-segment stack chaining); handler 0x6e91d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8d94 (push 0x6e91c0 followed by fs-segment stack chaining); handler 0x6e91c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8f10 (push 0x6e9133 followed by fs-segment stack chaining); handler 0x6e9133 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e8f31 (push 0x6e9109 followed by fs-segment stack chaining); handler 0x6e9109 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e8d38(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  HWND hWnd;
  int iVar5;
  int extraout_EDX;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  int *local_134;
  int *local_130;
  int *local_12c;
  undefined4 local_128;
  int *local_124;
  int *local_120;
  int *local_11c;
  int *local_118;
  int *local_114;
  int *local_110;
  int *local_10c;
  int *local_108;
  int *local_104;
  int *local_100;
  int *local_fc;
  int *local_f8;
  int *local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined1 local_e8 [5];
  undefined1 local_e3;
  undefined1 local_e2;
  undefined1 local_dc [16];
  undefined1 local_cc [112];
  undefined4 uStackY_5c;
  int iStackY_58;
  undefined1 *puStackY_54;
  undefined1 *puStackY_50;
  int iStackY_4c;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined1 auStack_36 [2];
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  iVar5 = 0x26;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (undefined1 *)0x6e8d5c;
  FUN_00405e38(local_e8,PTR_DAT_0040c508);
  local_24 = &LAB_006e9288;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  puStack_30 = &LAB_006e91d1;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  puStack_2c = local_8 + 4;
  local_20 = local_8 + 4;
  piVar1 = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  iVar5 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)(auStack_36 + -10);
  FUN_004055e8(&local_ec,DAT_0078db9c,s_xml_activity_xml_006e92a0);
  (**(code **)(*piVar1 + 0x54))(piVar1,local_ec);
  if (*(int *)PTR_DAT_00786d08 == 0) {
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00786d08 = uVar2;
  }
  uVar2 = FUN_0058f038(piVar1);
  uVar2 = FUN_00589780(uVar2,s_plugins_006e92bc);
  FUN_00589674(uVar2,&local_f0);
  FUN_005e5b04(local_f0,local_8 + -0x14);
  iVar3 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
  if (-1 < (int)(*(undefined1 **)(iVar3 + 8) + -1)) {
    local_c = 0;
    local_20 = *(undefined1 **)(iVar3 + 8);
    do {
      uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
      FUN_005ecadc(uVar2,local_c,&local_f4);
      iVar3 = (**(code **)(*local_f4 + 0x34))(local_f4,&DAT_006e92dc);
      if ((extraout_EDX == 0) && (iVar3 == 2)) {
        uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
        FUN_005ecadc(uVar2,local_c,&local_f8);
        iVar3 = (**(code **)(*local_f8 + 0x5c))(local_f8,u_rewards_006e92e8);
        if (-1 < (int)(*(undefined1 **)(iVar3 + 8) + -1)) {
          local_10 = 0;
          local_24 = *(undefined1 **)(iVar3 + 8);
          do {
            uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
            FUN_005ecadc(uVar2,local_c,&local_100);
            uVar2 = (**(code **)(*local_100 + 0x5c))(local_100,u_rewards_006e92e8);
            FUN_005ecadc(uVar2,local_10,&local_fc);
            iVar3 = (**(code **)(*local_fc + 0x90))();
            iVar3 = *(int *)(iVar3 + 8);
            if (-1 < iVar3 + -1) {
              iStackY_4c = *in_FS_OFFSET;
              *in_FS_OFFSET = (int)&iStackY_4c;
              puStackY_50 = (undefined1 *)0x6e8f23;
              local_28 = iVar3;
              puVar4 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_006eb5e0);
              puStackY_54 = &LAB_006e9109;
              iStackY_58 = *in_FS_OFFSET;
              *in_FS_OFFSET = (int)&iStackY_58;
              uStackY_5c = 0x6e8f41;
              puStackY_50 = local_8 + 4;
              uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
              uStackY_5c = 0x6e8f4f;
              FUN_005ecadc(uVar2,local_c,&local_10c);
              uStackY_5c = 0x6e8f5f;
              uVar2 = (**(code **)(*local_10c + 0x5c))(local_10c,u_rewards_006e92e8);
              uStackY_5c = 0x6e8f6d;
              FUN_005ecadc(uVar2,local_10,&local_108);
              uStackY_5c = 0x6e8f7b;
              uVar2 = (**(code **)(*local_108 + 0x90))();
              uStackY_5c = 0x6e8f89;
              FUN_005ecadc(uVar2,0,&local_104);
              uStackY_5c = 0x6e8f99;
              uVar2 = (**(code **)(*local_104 + 0x34))(local_104,&DAT_006e92dc);
              *puVar4 = uVar2;
              uStackY_5c = 0x6e8fab;
              uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
              uStackY_5c = 0x6e8fb9;
              FUN_005ecadc(uVar2,local_c,&local_118);
              uStackY_5c = 0x6e8fc9;
              uVar2 = (**(code **)(*local_118 + 0x5c))(local_118,u_rewards_006e92e8);
              uStackY_5c = 0x6e8fd7;
              FUN_005ecadc(uVar2,local_10,&local_114);
              uStackY_5c = 0x6e8fe5;
              uVar2 = (**(code **)(*local_114 + 0x90))();
              uStackY_5c = 0x6e8ff3;
              FUN_005ecadc(uVar2,0,&local_110);
              uStackY_5c = 0x6e9003;
              uVar2 = (**(code **)(*local_110 + 0x34))(local_110,u_type_006e92fc);
              puVar4[1] = uVar2;
              uStackY_5c = 0x6e9016;
              uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
              uStackY_5c = 0x6e9024;
              FUN_005ecadc(uVar2,local_c,&local_124);
              uStackY_5c = 0x6e9034;
              uVar2 = (**(code **)(*local_124 + 0x5c))(local_124,u_rewards_006e92e8);
              uStackY_5c = 0x6e9042;
              FUN_005ecadc(uVar2,local_10,&local_120);
              uStackY_5c = 0x6e9050;
              uVar2 = (**(code **)(*local_120 + 0x90))();
              uStackY_5c = 0x6e905e;
              FUN_005ecadc(uVar2,0,&local_11c);
              uStackY_5c = 0x6e906e;
              uVar2 = (**(code **)(*local_11c + 0x34))(local_11c,&DAT_006e930c);
              puVar4[2] = uVar2;
              uStackY_5c = 0x6e9081;
              uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_plugins_006e92c8);
              uStackY_5c = 0x6e908f;
              FUN_005ecadc(uVar2,local_c,&local_134);
              uStackY_5c = 0x6e909f;
              uVar2 = (**(code **)(*local_134 + 0x5c))(local_134,u_rewards_006e92e8);
              uStackY_5c = 0x6e90ad;
              FUN_005ecadc(uVar2,local_10,&local_130);
              uStackY_5c = 0x6e90bb;
              uVar2 = (**(code **)(*local_130 + 0x90))();
              uStackY_5c = 0x6e90c9;
              FUN_005ecadc(uVar2,0,&local_12c);
              uStackY_5c = 0x6e90df;
              (**(code **)(*local_12c + 0x4c))(local_12c,&PTR_DAT_006e9318,&local_128);
              uStackY_5c = 0x6e90f0;
              FUN_00405564(puVar4 + 3,local_128);
              uStackY_5c = 0x6e90ff;
              FUN_00428b94(*(undefined4 *)PTR_DAT_00786d08,puVar4);
              *in_FS_OFFSET = iStackY_58;
              *in_FS_OFFSET = iStackY_4c;
            }
            local_10 = local_10 + 1;
            local_24 = local_24 + -1;
          } while (local_24 != (undefined1 *)0x0);
        }
      }
      local_c = local_c + 1;
      local_20 = local_20 + -1;
    } while (local_20 != (undefined1 *)0x0);
  }
  FUN_00405374(local_dc,s_yyyy_m_d_006e9328);
  local_e3 = 0x2d;
  FUN_00405374(local_cc,s_HH_MM_SS_006e933c);
  local_e2 = 0x3a;
  *in_FS_OFFSET = iVar5;
  FUN_004043ac(piVar1,iVar5,local_8 + 4);
  lParam = 0;
  wParam = 0;
  Msg = 0x7f0;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  iStackY_4c = 0x6e91bf;
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

