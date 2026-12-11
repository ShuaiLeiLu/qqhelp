// rea decompile_all
// name: FUN_006a6fa4
// address: 0x6a6fa4
// body: available
// range: 0x6a6fa4-0x6a727e inclusive
// range: 0x6a7289-0x6a72c9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a6fdc (push 0x6a72ca followed by fs-segment stack chaining); handler 0x6a72ca lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a702e (push 0x6a727f followed by fs-segment stack chaining); handler 0x6a727f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a6fa4(undefined4 *param_1)

{
  bool bVar1;
  undefined1 *puVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [28];
  undefined4 local_28;
  undefined4 local_14;
  int *local_c;
  undefined4 local_8;
  
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_64 = (undefined1 *)0x6a6fd1;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_68 = &LAB_006a72ca;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  if ((param_1[0x2e] == 0xd) && (puStack_64 = local_44 + 0x40, param_1[0x2d] == 0xd))
  goto LAB_006a7291;
  puStack_70 = (undefined1 *)0x6a700b;
  puStack_64 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_CheckWoPe_006a7318,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a72e0);
  puStack_70 = (undefined1 *)0x6a7021;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenWoPe_006a732c,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a72e0);
  bVar1 = false;
  puStack_74 = &LAB_006a727f;
  uStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_78;
  puStack_70 = local_44 + 0x40;
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_UpWo_006a733c);
  if (((cVar3 != '\0') && ((int)param_1[0x2d] < 8)) ||
     (cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_UpWoKY_006a734c), cVar3 != '\0'))
  {
    local_28 = 1;
    local_14 = param_1[0x2d];
    FUN_0069a0c4(param_1,0x48,local_44,&local_8,1);
    FUN_00405b74(&local_48,local_8);
    FUN_005e5b04(local_48,&local_c);
    uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_level_006a7360);
    if (extraout_EDX == param_1[0x17]) {
      if (uVar4 <= (uint)param_1[0x16]) {
LAB_006a70c9:
        iVar5 = (**(code **)(*local_c + 0x34))(local_c,u_money_006a7370);
        if (extraout_EDX_00 == 0) {
          if (iVar5 != 0) {
LAB_006a70e4:
            uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_money_006a7370);
            if (extraout_EDX_01 == param_1[0xd]) {
              if (uVar4 <= (uint)param_1[0xc]) {
LAB_006a70ff:
                cVar3 = (**(code **)(*local_c + 0x2c))(local_c,u_iscdtime_006a7380);
                if (cVar3 == '\0') {
                  FUN_0069a0c4(param_1,0x49,local_44,&local_8,1);
                  FUN_00405b74(&local_4c,local_8);
                  FUN_005e5b04(local_4c,&local_c);
                  FUN_006e2554(PTR_DAT_006cc7a8,0x49,local_44,local_c);
                  bVar1 = true;
                }
              }
            }
            else if (extraout_EDX_01 <= (int)param_1[0xd]) goto LAB_006a70ff;
          }
        }
        else if (0 < extraout_EDX_00) goto LAB_006a70e4;
      }
    }
    else if (extraout_EDX <= (int)param_1[0x17]) goto LAB_006a70c9;
  }
  cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_UpPe_006a7398);
  if (((cVar3 != '\0') && ((int)param_1[0x2e] < 8)) ||
     (cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_UpPeKY_006a73a8), cVar3 != '\0'))
  {
    local_28 = 2;
    local_14 = param_1[0x2e];
    FUN_0069a0c4(param_1,0x48,local_44,&local_8,1);
    FUN_00405b74(&local_50,local_8);
    FUN_005e5b04(local_50,&local_c);
    uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_level_006a7360);
    if (extraout_EDX_02 == param_1[0x17]) {
      if (uVar4 <= (uint)param_1[0x16]) {
LAB_006a71e5:
        iVar5 = (**(code **)(*local_c + 0x34))(local_c,u_money_006a7370);
        if (extraout_EDX_03 == 0) {
          if (iVar5 != 0) {
LAB_006a7200:
            uVar4 = (**(code **)(*local_c + 0x34))(local_c,u_money_006a7370);
            if (extraout_EDX_04 == param_1[0xd]) {
              if (uVar4 <= (uint)param_1[0xc]) {
LAB_006a721b:
                cVar3 = (**(code **)(*local_c + 0x2c))(local_c,u_iscdtime_006a7380);
                if (cVar3 == '\0') {
                  FUN_0069a0c4(param_1,0x49,local_44,&local_8,1);
                  FUN_00405b74(&local_54,local_8);
                  FUN_005e5b04(local_54,&local_c);
                  FUN_006e2554(PTR_DAT_006cc7a8,0x49,local_44,local_c);
                  bVar1 = true;
                }
              }
            }
            else if (extraout_EDX_04 <= (int)param_1[0xd]) goto LAB_006a721b;
          }
        }
        else if (0 < extraout_EDX_03) goto LAB_006a7200;
      }
    }
    else if (extraout_EDX_02 <= (int)param_1[0x17]) goto LAB_006a71e5;
  }
  if (bVar1) {
    (**(code **)*param_1)(param_1,0);
  }
  puVar2 = puStack_70;
  *in_FS_OFFSET = uStack_78;
  puStack_70 = (undefined1 *)0x6a7291;
  FUN_00407300(&local_c,uStack_78,puVar2);
LAB_006a7291:
  puVar2 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_006a72d1;
  puStack_68 = (undefined1 *)0x6a72ab;
  FUN_00405a00(&local_54,4,puVar2);
  puStack_68 = (undefined1 *)0x6a72b9;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6a72c1;
  FUN_00407300(&local_c);
  puStack_68 = (undefined1 *)0x6a72c9;
  FUN_004052dc(&local_8);
  return;
}

