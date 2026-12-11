// rea decompile_all
// name: FUN_007212c4
// address: 0x7212c4
// body: available
// range: 0x7212c4-0x7214e7 inclusive
// range: 0x7214f2-0x721532 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7212f7 (push 0x721533 followed by fs-segment stack chaining); handler 0x721533 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x721305 (push 0x7214e8 followed by fs-segment stack chaining); handler 0x7214e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007212c4(int param_1)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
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
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x7212ec;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_00721533;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_8c = &LAB_007214e8;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_88 = local_64 + 0x60;
  puStack_7c = local_64 + 0x60;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenBlueLand_00721548);
  if (cVar3 == '\0') {
    *in_FS_OFFSET = uStack_90;
  }
  else {
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenBlueLand_007215ac,
                 s_http___farm_qzone_qq_com_cgi_bin_0072156c);
    iVar7 = 0;
    if ((int)DAT_0078dc08[0x19] < 0x28) {
      *in_FS_OFFSET = uStack_90;
    }
    else {
      iVar4 = FUN_00406858(DAT_0078dc08[0x28]);
      if (-1 < iVar4 + -1) {
        iVar6 = 0;
        do {
          if (0xf < *(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68)) {
            iVar7 = iVar7 + 1;
          }
          iVar6 = iVar6 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      iVar4 = FUN_00406858(DAT_0078dc08[0x28]);
      if (iVar7 == iVar4) {
        *in_FS_OFFSET = uStack_90;
      }
      else {
        iVar4 = FUN_00406858(DAT_0078dc08[0x28]);
        if (-1 < iVar4 + -1) {
          iVar6 = 0;
          do {
            if (*(int *)(DAT_0078dc08[0x28] + 0x14 + iVar6 * 0x68) == 8) {
              iVar7 = iVar7 + 1;
            }
            iVar6 = iVar6 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        uVar8 = iVar7 == 0;
        if ((bool)uVar8) {
          *in_FS_OFFSET = uStack_90;
        }
        else {
          local_44 = 0;
          local_40 = 0;
          local_5c = 0;
          local_58 = 0;
          local_54 = 0;
          local_50 = 0;
          FUN_006ebda4(local_8,0x105,local_64,&local_c,1);
          FUN_00405b74(&local_68,local_c);
          FUN_005e5b04(local_68,&local_10);
          (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007215c0,&local_6c);
          FUN_00405cb0(local_6c,&DAT_007215d0);
          if ((bool)uVar8) {
            local_44 = 1;
            local_40 = 0;
            FUN_006ebda4(local_8,CONCAT22(extraout_var,0x105),local_64,&local_c,1);
            FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0x105),local_64,local_10);
            iVar7 = *(int *)(local_8 + 0x44);
            uVar1 = *(uint *)(local_8 + 0x40);
            uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_coupon_007215d8);
            *(uint *)(local_8 + 0x40) = uVar1 - uVar5;
            *(uint *)(local_8 + 0x44) = (iVar7 - extraout_EDX) - (uint)(uVar1 < uVar5);
            FUN_007212c4(local_8);
            (**(code **)*DAT_0078dc08)(DAT_0078dc08,0);
          }
          puVar2 = puStack_88;
          *in_FS_OFFSET = uStack_90;
          puStack_88 = (undefined1 *)0x7214fa;
          FUN_00407300(&local_10,uStack_90,puVar2);
        }
      }
    }
  }
  puVar2 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_0072153a;
  puStack_80 = (undefined1 *)0x721514;
  FUN_00405a00(&local_6c,2,puVar2);
  puStack_80 = (undefined1 *)0x721522;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x72152a;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x721532;
  FUN_004052dc(&local_c);
  return;
}

