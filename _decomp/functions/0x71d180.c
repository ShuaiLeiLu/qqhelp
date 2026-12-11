// rea decompile_all
// name: FUN_0071d180
// address: 0x71d180
// body: available
// range: 0x71d180-0x71d3c1 inclusive
// range: 0x71d3cc-0x71d42c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71d1c6 (push 0x71d42d followed by fs-segment stack chaining); handler 0x71d42d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71d1d8 (push 0x71d3c2 followed by fs-segment stack chaining); handler 0x71d3c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071d180(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined4 uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  int local_90;
  undefined1 local_8c;
  int local_88;
  undefined1 local_84;
  undefined4 local_80;
  undefined4 local_7c;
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
  int local_3c;
  int local_38;
  undefined4 local_34;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_70 = 0;
  local_74 = 0;
  local_68 = 0;
  local_6c = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_a0 = (undefined1 *)0x71d1bb;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_a4 = &LAB_0071d42d;
  uStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a8;
  local_5 = 0;
  puStack_b0 = &LAB_0071d3c2;
  uStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b4;
  puStack_ac = local_64 + 0x60;
  puStack_a0 = local_64 + 0x60;
  FUN_0040d0a8(param_2,&local_6c);
  FUN_004055a4(&local_6c,s__XTLevelUpShelf_0071d448);
  FUN_00405b74(&local_68,local_6c);
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_68);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_b4;
    goto LAB_0071d3cc;
  }
  iVar4 = *(int *)(*(int *)(param_1 + 600) + 8 + param_2 * 0x68);
  if (iVar4 == 0x1e) {
    *in_FS_OFFSET = uStack_b4;
    goto LAB_0071d3cc;
  }
  uVar3 = (iVar4 + 1) * 0x96;
  iVar4 = (int)uVar3 >> 0x1f;
  if (iVar4 == *(int *)(param_1 + 0x44)) {
    if (uVar3 <= *(uint *)(param_1 + 0x40)) {
LAB_0071d264:
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_38 = param_2 >> 0x1f;
      local_3c = param_2;
      if ((*(int *)(*(int *)(param_1 + 600) + 8 + param_2 * 0x68) == 0xf) &&
         (*(int *)(*(int *)(param_1 + 600) + 0x2c + param_2 * 0x68) == 0)) {
        FUN_0040d0a8(param_2,&local_74);
        FUN_004055a4(&local_74,s__XTLevelUpQuality_0071d460);
        FUN_00405b74(&local_70,local_74);
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_70);
        if (cVar2 == '\0') {
          *in_FS_OFFSET = uStack_b4;
          goto LAB_0071d3cc;
        }
        local_34 = 1;
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
        local_34 = 0;
      }
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCXTLevelUpShelf_0071d4bc,
                   s_http___nc_qzone_qq_com_cgi_bin_c_0071d47c);
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0xb7),local_64,&local_c,1);
      FUN_00405b74(&local_78,local_c);
      FUN_005e5b04(local_78,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0071d4d4,&local_7c);
      FUN_00405cb0(local_7c,&DAT_0071d4e4);
      if ((bool)uVar5) {
        local_5 = 1;
        local_90 = param_2 + 1;
        local_8c = 0;
        local_88 = (*(int *)(*(int *)(param_1 + 600) + 8 + param_2 * 0x68) + 1) * 0x96;
        local_84 = 0;
        FUN_0040e878(&DAT_0071d4f0,&local_90,1,&local_80);
        FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
      }
      *in_FS_OFFSET = uStack_b4;
      goto LAB_0071d3cc;
    }
  }
  else if (iVar4 <= *(int *)(param_1 + 0x44)) goto LAB_0071d264;
  *in_FS_OFFSET = uStack_b4;
LAB_0071d3cc:
  puVar1 = puStack_a0;
  *in_FS_OFFSET = uStack_a8;
  puStack_a0 = &LAB_0071d434;
  puStack_a4 = (undefined1 *)0x71d3e1;
  FUN_004052dc(&local_80,uStack_a8,puVar1);
  puStack_a4 = (undefined1 *)0x71d3ee;
  FUN_00405a00(&local_7c,2);
  puStack_a4 = (undefined1 *)0x71d3f6;
  FUN_004052dc(&local_74);
  puStack_a4 = (undefined1 *)0x71d3fe;
  FUN_004059e8(&local_70);
  puStack_a4 = (undefined1 *)0x71d406;
  FUN_004052dc(&local_6c);
  puStack_a4 = (undefined1 *)0x71d40e;
  FUN_004059e8(&local_68);
  puStack_a4 = (undefined1 *)0x71d41c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_a4 = (undefined1 *)0x71d424;
  FUN_00407300(&local_10);
  puStack_a4 = (undefined1 *)0x71d42c;
  FUN_004052dc(&local_c);
  return;
}

