// rea decompile_all
// name: FUN_006b1670
// address: 0x6b1670
// body: available
// range: 0x6b1670-0x6b18f6 inclusive
// range: 0x6b1901-0x6b1981 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b16a6 (push 0x6b1982 followed by fs-segment stack chaining); handler 0x6b1982 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b16c5 (push 0x6b18f7 followed by fs-segment stack chaining); handler 0x6b18f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b1670(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int *unaff_EBX;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  float10 in_ST0;
  float10 in_ST1;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_78;
  undefined4 local_74;
  undefined1 local_70;
  undefined4 local_6c;
  uint local_68;
  undefined4 *local_64;
  undefined1 *local_60;
  int local_5c;
  int *local_58;
  undefined4 *local_54;
  undefined *puStack_50;
  undefined4 local_4c;
  undefined8 local_48;
  undefined4 *local_40;
  undefined4 uStack_3c;
  int local_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0x11;
  do {
    local_c = 0;
    local_14 = local_14 - 1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  iStack_24 = 0x6b169b;
  local_8 = local_14;
  FUN_00405e38(&local_54,PTR_DAT_006cc510);
  puStack_28 = &LAB_006b1982;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  local_8 = local_8 & 0xffffff;
  iStack_24 = (int)register0x00000010 + -4;
  if (*(char *)(param_1 + 0x144) == '\0') {
    puStack_34 = &LAB_006b18f7;
    local_38 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_38;
    uStack_3c = 0x6b16de;
    iStack_30 = (int)register0x00000010 + -4;
    iStack_24 = (int)register0x00000010 + -4;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdWork_006b19dc,
                 s_http___mc_qzone_qq_com_cgi_bin_c_006b199c);
    local_4c = 0;
    uStack_3c = 1;
    local_40 = &local_c;
    local_48 = 1.2055482487631905e-306;
    local_38 = param_2;
    FUN_0069a0c4(param_1,0x28,&local_54);
    local_48 = (double)CONCAT44(0x6b171a,(undefined *)local_48);
    FUN_00405b74(&local_58,local_c);
    local_48 = (double)CONCAT44(0x6b1725,(undefined *)local_48);
    FUN_005e5b04(local_58,(int)register0x00000010 + -0x18);
    local_48 = (double)CONCAT44(0x6b1732,(undefined *)local_48);
    iVar2 = FUN_004058e0(&DAT_006b19f0,local_c);
    uVar3 = iVar2 == 0;
    if (iVar2 < 1) {
      local_48 = (double)CONCAT44(0x6b176b,(undefined *)local_48);
      (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006b1a48,&local_5c);
      local_48 = (double)CONCAT44(0x6b1778,(undefined *)local_48);
      FUN_00405cb0(local_5c,&DAT_006b1a58);
      if ((bool)uVar3) {
        local_8 = CONCAT13(1,(undefined3)local_8);
        local_48 = (double)CONCAT44(0x6b178c,(undefined *)local_48);
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        local_48 = (double)in_ST0;
        local_4c = 0;
        puStack_50 = (undefined *)0x4;
        local_54 = (undefined4 *)0x6b179c;
        FUN_004ad71c();
        *(double *)(*(int *)(param_1 + 300) + 0x20) = (double)in_ST1;
        local_48 = (double)CONCAT44(0x6b17bd,(undefined *)local_48);
        FUN_0040d0a8(*(undefined1 *)(*(int *)(param_1 + 300) + 1),&local_60);
        local_48._0_4_ = &DAT_006b1a64;
        local_48._4_4_ = local_60;
        local_4c = *(undefined4 *)(*(int *)(param_1 + 300) + 0x10);
        puStack_50 = &DAT_006b1a64;
        local_54 = (undefined4 *)0x6b17e6;
        FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 300) + 4),&local_64);
        local_54 = local_64;
        local_58 = (int *)0x6b17f6;
        FUN_0040565c(&local_14,5);
        local_58 = &local_10;
        local_7c = *(undefined4 *)(*(int *)(param_1 + 300) + 0x10);
        local_78 = 0xb;
        local_74 = *(undefined4 *)(*(int *)(param_1 + 300) + 8);
        local_70 = 0xb;
        local_6c = *(undefined4 *)(*(int *)(param_1 + 300) + 4);
        local_68 = local_68 & 0xffffff00;
        local_5c = 0x6b183f;
        FUN_0040e878(&DAT_006b1a70,&local_7c,2);
        local_58 = (int *)&DAT_006b1a88;
        local_5c = local_10;
        local_60 = &LAB_006b1a9c;
        local_64 = (undefined4 *)0x6b185c;
        FUN_0040565c(&local_88,3);
        local_64 = (undefined4 *)0x6b186a;
        FUN_00405b74(&local_84,local_88);
        local_64 = &local_84;
        local_68 = 0x6b1881;
        FUN_004055e8(&local_94,local_14,s__cost_006b1ab4);
        local_68 = 0x6b1892;
        FUN_00405b74(&local_90,local_94);
        local_68 = 0x6b18aa;
        (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))
                  (*(int **)PTR_DAT_00787528,local_90,&local_8c);
        puVar1 = local_48._4_4_;
        local_48 = (double)CONCAT44(0x6b18b6,(undefined *)local_48);
        FUN_00405ba0(puVar1,local_8c);
        local_48 = (double)CONCAT44(0x6b18c1,(undefined *)local_48);
        FUN_00405564(&local_80,local_84);
        local_48 = (double)CONCAT44(0x6b18d3,(undefined *)local_48);
        FUN_006e23a0(PTR_DAT_006cc7a8,local_80,0xff);
      }
      else {
        local_48 = (double)CONCAT44(0x6b18e2,(undefined *)local_48);
        iVar2 = FUN_004058e0(&DAT_006b1ac4,local_c);
        if (0 < iVar2) {
          *(undefined1 *)(param_1 + 0x145) = 1;
        }
      }
    }
    else {
      local_48 = (double)CONCAT44(0x6b1742,(undefined *)local_48);
      FUN_006b7c94(DAT_0078d9f8,1);
      local_48 = (double)CONCAT44(0x6b1756,(undefined *)local_48);
      FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006b1a00,0xff);
    }
    *in_FS_OFFSET = (int)local_40;
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = (int)puStack_34;
  puStack_2c = &LAB_006b1989;
  iStack_30 = 0x6b1919;
  FUN_004052dc(&local_94,puStack_34,puVar1);
  iStack_30 = 0x6b1929;
  FUN_00405a00(&local_90,2);
  iStack_30 = 0x6b1934;
  FUN_004052dc(&local_88);
  iStack_30 = 0x6b193c;
  FUN_004059e8(&local_84);
  iStack_30 = 0x6b1944;
  FUN_004052dc(&local_80);
  iStack_30 = 0x6b1951;
  FUN_00405300(&local_64,2);
  iStack_30 = 0x6b195e;
  FUN_00405a00(&local_5c,2);
  iStack_30 = 0x6b196c;
  FUN_00405f08(&local_54,PTR_DAT_006cc510);
  iStack_30 = 0x6b1974;
  FUN_00407300((int)register0x00000010 + -0x18);
  iStack_30 = 0x6b1981;
  FUN_00405300(&local_14,3);
  return;
}

