// rea decompile_all
// name: FUN_006b7508
// address: 0x6b7508
// body: available
// range: 0x6b7508-0x6b778a inclusive
// range: 0x6b7795-0x6b77fd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b753e (push 0x6b77fe followed by fs-segment stack chaining); handler 0x6b77fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b7550 (push 0x6b778b followed by fs-segment stack chaining); handler 0x6b778b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b7508(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int *unaff_EBX;
  uint uVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c [2];
  undefined4 local_94;
  undefined1 local_90;
  int local_8c;
  undefined1 local_88;
  undefined4 *local_84;
  undefined1 local_80;
  undefined4 local_7c;
  undefined1 local_78;
  undefined4 local_74;
  undefined1 local_70;
  undefined4 local_6c;
  undefined1 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 *local_54;
  undefined4 local_50;
  undefined1 local_4c [4];
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 *local_40;
  undefined4 *local_3c;
  undefined *local_38;
  int local_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  int local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar2 = 0x14;
  do {
    uStack_c = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  puStack_20 = (undefined1 *)0x6b7533;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_24 = &LAB_006b77fe;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  uStack_c = uStack_c & 0xffffff;
  local_30 = &LAB_006b778b;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_38 = (undefined *)0x6b7569;
  puStack_2c = local_4c + 0x48;
  puStack_20 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCSpriteUseTool_006b7864,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b781c);
  local_44 = 0;
  local_40 = (undefined4 *)0x0;
  local_3c = (undefined4 *)0x0;
  uVar3 = (uint)(param_4 <= *(int *)(param_1 + 0x1a8));
  if (param_4 <= *(int *)(param_1 + 0x1ac)) {
    uVar3 = 2;
  }
  if (param_4 <= *(int *)(param_1 + 0x1b0)) {
    uVar3 = 3;
  }
  uVar4 = uVar3 == 0;
  if ((bool)uVar4) {
    local_38 = &DAT_006b787c;
    local_3c = (undefined4 *)0x6b75cb;
    FUN_0040d0a8(param_4,&local_54);
    local_3c = local_54;
    local_40 = (undefined4 *)&DAT_006b7894;
    local_44 = 0x6b75e0;
    FUN_0040565c(&local_50,3);
    local_44 = 0x6b75f2;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_50,0xff);
    *in_FS_OFFSET = (int)local_40;
  }
  else {
    local_38 = (undefined *)0x6b7609;
    FUN_0040d0a8(param_2,&local_58);
    local_38 = (undefined *)0x6b7614;
    FUN_00405374(&local_34,local_58);
    local_28 = param_4;
    local_38 = (undefined *)0x1;
    local_3c = &local_10;
    local_40 = (undefined4 *)0x6b762f;
    local_30 = (undefined1 *)uVar3;
    FUN_0069a0c4(param_1,8,local_4c);
    local_40 = (undefined4 *)0x6b763a;
    FUN_00405b74(&local_5c,local_10);
    local_40 = (undefined4 *)0x6b7645;
    FUN_005e5b04(local_5c,local_4c + 0x38);
    local_40 = (undefined4 *)0x6b7655;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006b78a8,&local_60);
    local_40 = (undefined4 *)0x6b7662;
    FUN_00405cb0(local_60,&DAT_006b78b8);
    if ((bool)uVar4) {
      uStack_c = CONCAT13(1,(undefined3)uStack_c);
      if (uVar3 == 1) {
        *(int *)(param_1 + 0x1a8) = *(int *)(param_1 + 0x1a8) + -1;
      }
      else if (uVar3 == 2) {
        *(int *)(param_1 + 0x1ac) = *(int *)(param_1 + 0x1ac) + -1;
      }
      else if (uVar3 == 3) {
        *(int *)(param_1 + 0x1b0) = *(int *)(param_1 + 0x1b0) + -1;
      }
      local_40 = &local_64;
      local_94 = *(undefined4 *)(*(int *)(param_1 + 0x164) + 4 + local_8 * 0x58);
      local_90 = 0xb;
      local_8c = param_4;
      local_88 = 0;
      local_44 = 0x6b76c9;
      local_9c[0] = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_addExp_006b78c0);
      local_84 = local_9c;
      local_80 = 0x10;
      local_7c = *(undefined4 *)(param_1 + 0x1a8);
      local_78 = 0;
      local_74 = *(undefined4 *)(param_1 + 0x1ac);
      local_70 = 0;
      local_6c = *(undefined4 *)(param_1 + 0x1b0);
      local_68 = 0;
      uStack_48 = 0x6b771e;
      FUN_0040e878(&LAB_006b78d8,&local_94,5);
      local_44 = 0x6b7730;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_64,0xff);
    }
    else {
      local_40 = (undefined4 *)0x6b7745;
      (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_direction_006b7910,&local_a8);
      local_44 = 0x6b775b;
      FUN_00405c00(&local_a4,&LAB_006b7928,local_a8);
      local_44 = 0x6b776c;
      FUN_00405564(&local_a0,local_a4);
      local_44 = 0x6b7781;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_a0,0xff);
    }
    *in_FS_OFFSET = (int)local_40;
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_006b7805;
  local_30 = (undefined1 *)0x6b77b2;
  FUN_00405a00(&local_a8,2,puVar1);
  local_30 = (undefined1 *)0x6b77bd;
  FUN_004052dc(&local_a0);
  local_30 = (undefined1 *)0x6b77c5;
  FUN_004052dc(&local_64);
  local_30 = (undefined1 *)0x6b77d2;
  FUN_00405a00(&local_60,2);
  local_30 = (undefined1 *)0x6b77df;
  FUN_00405300(&local_58,3);
  local_30 = (undefined1 *)0x6b77ed;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  local_30 = (undefined1 *)0x6b77f5;
  FUN_00407300(local_4c + 0x38);
  local_30 = (undefined1 *)0x6b77fd;
  FUN_004052dc(&local_10);
  return;
}

