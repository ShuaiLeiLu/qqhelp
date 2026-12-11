// rea decompile_all
// name: FUN_0070ab18
// address: 0x70ab18
// body: available
// range: 0x70ab18-0x70ad2c inclusive
// range: 0x70ad37-0x70ad87 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70ab53 (push 0x70ad88 followed by fs-segment stack chaining); handler 0x70ad88 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70ab61 (push 0x70ad2d followed by fs-segment stack chaining); handler 0x70ad2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070ab18(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int extraout_EDX;
  undefined2 extraout_var;
  int extraout_EDX_00;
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
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_2c;
  undefined4 local_28;
  uint local_10;
  int *local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_88 = (undefined1 *)0x70ab48;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_0070ad88;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_98 = &LAB_0070ad2d;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_94 = local_64 + 0x60;
  puStack_88 = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuy25Tool_0070ad9c);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_9c;
    goto LAB_0070ad3f;
  }
  local_10 = 0;
  iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x638));
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      if (**(int **)(*(int *)(param_1 + 0x638) + iVar4 * 8) == 2) {
        local_10 = local_10 + *(int *)(*(int *)(param_1 + 0x638) + 4 + iVar4 * 8);
        break;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  uVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuy25ToolEdt_0070adbc);
  if ((int)local_10 >> 0x1f == extraout_EDX) {
    if (local_10 < uVar5) {
LAB_0070abfe:
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBuyDQ_0070ae24,
                   s_http___farm_qzone_qq_com_cgi_bin_0070ade8);
      local_54 = 0;
      local_50 = 0;
      local_5c = 0;
      local_58 = 0;
      local_3c = 3;
      local_38 = 0;
      local_44 = 0x2393;
      local_40 = 0;
      local_2c = 1;
      local_28 = 0;
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0xd6),local_64,&local_8,1);
      FUN_00405b74(&local_68,local_8);
      FUN_005e5b04(local_68,&local_c);
      iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_code_0070ae30);
      if ((extraout_EDX_00 == 0) && (iVar3 == 1)) {
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoBuy25ToolEdt_0070adbc,&local_74,
                   &DAT_0070ae40);
        (**(code **)(*local_c + 0x4c))(local_c,u_coupon_0070ae90,&local_78,&DAT_0070ae58,local_74);
        FUN_00405c68(&local_70,4);
        FUN_00405564(&local_6c,local_70);
        FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
      }
      else {
        iVar3 = FUN_004058e0(&DAT_0070aea8,local_8);
        if (0 < iVar3) {
          FUN_006d28f8(PTR_DAT_006cc754,&LAB_0070aec0,0xff);
        }
      }
      puVar1 = puStack_94;
      *in_FS_OFFSET = uStack_9c;
      puStack_94 = (undefined1 *)0x70ad3f;
      FUN_00407300(&local_c,uStack_9c,puVar1);
      goto LAB_0070ad3f;
    }
  }
  else if ((int)local_10 >> 0x1f < extraout_EDX) goto LAB_0070abfe;
  *in_FS_OFFSET = uStack_9c;
LAB_0070ad3f:
  puVar1 = puStack_88;
  *in_FS_OFFSET = uStack_90;
  puStack_88 = &LAB_0070ad8f;
  puStack_8c = (undefined1 *)0x70ad59;
  FUN_00405a00(&local_78,3,puVar1);
  puStack_8c = (undefined1 *)0x70ad61;
  FUN_004052dc(&local_6c);
  puStack_8c = (undefined1 *)0x70ad69;
  FUN_004059e8(&local_68);
  puStack_8c = (undefined1 *)0x70ad77;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x70ad7f;
  FUN_00407300(&local_c);
  puStack_8c = (undefined1 *)0x70ad87;
  FUN_004052dc(&local_8);
  return;
}

