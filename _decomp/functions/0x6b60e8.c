// rea decompile_all
// name: FUN_006b60e8
// address: 0x6b60e8
// body: available
// range: 0x6b60e8-0x6b615f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b6115 (push 0x6b6468 followed by fs-segment stack chaining); handler 0x6b6468 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b6123 (push 0x6b6412 followed by fs-segment stack chaining); handler 0x6b6412 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b60e8(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  int iVar4;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  int *piStack_7c;
  int *piStack_78;
  int *piStack_74;
  int *piStack_70;
  int *piStack_6c;
  int *piStack_68;
  int *piStack_64;
  int *piStack_60;
  int *piStack_5c;
  int *piStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined1 local_4c [8];
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *piStack_c;
  undefined4 uStack_8;
  
  iVar3 = 0xf;
  do {
    uStack_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_1c = (undefined1 *)0x6b610a;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_20 = &LAB_006b6468;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  puStack_2c = &LAB_006b6412;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  *(undefined4 *)(param_1 + 0x1a8) = 0;
  *(undefined4 *)(param_1 + 0x1ac) = 0;
  *(undefined4 *)(param_1 + 0x1b0) = 0;
  *(undefined4 *)(param_1 + 0x1b4) = 0;
  *(undefined4 *)(param_1 + 0x1b8) = 0;
  *(undefined4 *)(param_1 + 0x19c) = 0;
  *(undefined4 *)(param_1 + 0x1a0) = 0;
  uVar5 = 1;
  *(undefined4 *)(param_1 + 0x1a4) = 0;
  uStack_34 = 0x6b617c;
  puStack_28 = local_4c + 0x48;
  puStack_1c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCSpriteBag_006b64c4,
               s_http___nc_qzone_qq_com_cgi_bin_c_006b6480);
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_34 = 1;
  puStack_38 = &uStack_8;
  uStack_3c = 0x6b61aa;
  FUN_0069a0c4(param_1,10,local_4c);
  uStack_3c = 0x6b61b5;
  FUN_00405b74(&uStack_50,uStack_8);
  uStack_3c = 0x6b61c0;
  FUN_005e5b04(uStack_50,&piStack_c);
  uStack_3c = 0x6b61d0;
  (**(code **)(*piStack_c + 0x4c))(piStack_c,u_ecode_006b64d4,&uStack_54);
  uStack_3c = 0x6b61dd;
  FUN_00405cb0(uStack_54,&DAT_006b64e4);
  if ((bool)uVar5) {
    uStack_3c = 0x6b61f0;
    iVar3 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        uStack_3c = 0x6b620f;
        uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
        uStack_3c = 0x6b6219;
        FUN_005ecadc(uVar1,iVar4,&piStack_58);
        uStack_3c = 0x6b6226;
        iVar2 = (**(code **)(*piStack_58 + 0x34))(piStack_58,u_type_006b6508);
        if ((extraout_EDX == 0) && (iVar2 == 0x25)) {
          uStack_3c = 0x6b6245;
          uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
          uStack_3c = 0x6b624f;
          FUN_005ecadc(uVar1,iVar4,&piStack_5c);
          uStack_3c = 0x6b625c;
          uVar1 = (**(code **)(*piStack_5c + 0x34))(piStack_5c,&DAT_006b6518);
          switch(uVar1) {
          case 0x18b:
            uStack_3c = 0x6b629e;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b62a8;
            FUN_005ecadc(uVar1,iVar4,&piStack_60);
            uStack_3c = 0x6b62b5;
            uVar1 = (**(code **)(*piStack_60 + 0x34))(piStack_60,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1a8) = uVar1;
            break;
          case 0x18c:
            uStack_3c = 0x6b62cd;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b62d7;
            FUN_005ecadc(uVar1,iVar4,&piStack_64);
            uStack_3c = 0x6b62e4;
            uVar1 = (**(code **)(*piStack_64 + 0x34))(piStack_64,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1ac) = uVar1;
            break;
          case 0x18d:
            uStack_3c = 0x6b62fc;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b6306;
            FUN_005ecadc(uVar1,iVar4,&piStack_68);
            uStack_3c = 0x6b6313;
            uVar1 = (**(code **)(*piStack_68 + 0x34))(piStack_68,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1b0) = uVar1;
            break;
          case 0x18e:
            uStack_3c = 0x6b632b;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b6335;
            FUN_005ecadc(uVar1,iVar4,&piStack_6c);
            uStack_3c = 0x6b6342;
            uVar1 = (**(code **)(*piStack_6c + 0x34))(piStack_6c,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1b4) = uVar1;
            break;
          case 399:
            uStack_3c = 0x6b635a;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b6364;
            FUN_005ecadc(uVar1,iVar4,&piStack_70);
            uStack_3c = 0x6b6371;
            uVar1 = (**(code **)(*piStack_70 + 0x34))(piStack_70,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1b8) = uVar1;
            break;
          case 400:
            uStack_3c = 0x6b6389;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b6393;
            FUN_005ecadc(uVar1,iVar4,&piStack_74);
            uStack_3c = 0x6b63a0;
            uVar1 = (**(code **)(*piStack_74 + 0x34))(piStack_74,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x19c) = uVar1;
            break;
          case 0x191:
            uStack_3c = 0x6b63b5;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b63bf;
            FUN_005ecadc(uVar1,iVar4,&piStack_78);
            uStack_3c = 0x6b63cc;
            uVar1 = (**(code **)(*piStack_78 + 0x34))(piStack_78,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1a0) = uVar1;
            break;
          case 0x192:
            uStack_3c = 0x6b63e1;
            uVar1 = (**(code **)(*piStack_c + 0x5c))(piStack_c,u_virtualtool_006b64ec);
            uStack_3c = 0x6b63eb;
            FUN_005ecadc(uVar1,iVar4,&piStack_7c);
            uStack_3c = 0x6b63f8;
            uVar1 = (**(code **)(*piStack_7c + 0x34))(piStack_7c,&LAB_006b6524);
            *(undefined4 *)(param_1 + 0x1a4) = uVar1;
          }
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  *in_FS_OFFSET = (int)puStack_38;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_006b646f;
  puStack_28 = (undefined1 *)0x6b643c;
  FUN_00405f54(&piStack_7c,PTR_DAT_005e53f8,10);
  puStack_28 = (undefined1 *)0x6b6449;
  FUN_00405a00(&uStack_54,2);
  puStack_28 = (undefined1 *)0x6b6457;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_28 = (undefined1 *)0x6b645f;
  FUN_00407300(&piStack_c);
  puStack_28 = (undefined1 *)0x6b6467;
  FUN_004052dc(&uStack_8);
  return;
}

