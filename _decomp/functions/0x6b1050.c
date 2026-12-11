// rea decompile_all
// name: FUN_006b1050
// address: 0x6b1050
// body: available
// range: 0x6b1050-0x6b1453 inclusive
// range: 0x6b145e-0x6b155a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b1085 (push 0x6b155b followed by fs-segment stack chaining); handler 0x6b155b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b109c (push 0x6b1454 followed by fs-segment stack chaining); handler 0x6b1454 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b1050(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 local_d8;
  undefined1 local_d4;
  undefined4 local_d0;
  undefined1 local_cc;
  undefined1 local_c4;
  undefined4 local_c0;
  undefined1 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 *local_40;
  int *piStack_3c;
  undefined4 local_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined4 uStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = 0x1a;
  do {
    local_c = 0;
    local_8 = local_8 - 1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  uStack_20 = (undefined1 *)0x6b107a;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  local_24 = &LAB_006b155b;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  local_8 = local_8 & 0xffffff;
  uVar3 = 1;
  puStack_30 = &LAB_006b1454;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_38 = 0x6b10b5;
  puStack_2c = local_54 + 0x50;
  uStack_20 = local_54 + 0x50;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdSale_006b15b8,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b1578);
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_24 = (undefined1 *)0x0;
  local_38 = 1;
  piStack_3c = &local_c;
  local_40 = (undefined4 *)0x6b10e9;
  FUN_0069a0c4(param_1,0x27,local_54);
  local_40 = (undefined4 *)0x6b10f4;
  FUN_00405b74(&local_58,local_c);
  local_40 = (undefined4 *)0x6b10ff;
  FUN_005e5b04(local_58,local_54 + 0x3c);
  local_40 = (undefined4 *)0x6b110f;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_006b15c8,&local_5c);
  local_40 = (undefined4 *)0x6b111c;
  FUN_00405cb0(local_5c,&DAT_006b15d8);
  if ((bool)uVar3) {
    local_8 = CONCAT13(1,(undefined3)local_8);
    local_40 = (undefined4 *)0x6b1130;
    FUN_0040d0a8(param_2,&local_64);
    local_40 = (undefined4 *)0x6b113d;
    FUN_004055a4(&local_64,s__sale_type_006b15e4);
    local_40 = (undefined4 *)0x6b1148;
    FUN_00405b74(&local_60,local_64);
    local_40 = (undefined4 *)0x6b1157;
    iVar2 = (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_60);
    if (iVar2 == 1) {
      local_40 = (undefined4 *)0x6b117e;
      FUN_0040d0a8(param_2,&local_70);
      local_40 = (undefined4 *)0x6b118b;
      FUN_004055a4(&local_70,s__oname_006b15f8);
      local_40 = (undefined4 *)0x6b1196;
      FUN_00405b74(&local_6c,local_70);
      local_40 = (undefined4 *)0x6b11a8;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))(*(int **)PTR_DAT_00787528,local_6c,&local_68)
      ;
      local_40 = (undefined4 *)0x6b11b3;
      FUN_00405564(&local_10,local_68);
      local_40 = (undefined4 *)0x6b11c0;
      FUN_00405374(local_54 + 0x40,&DAT_006b1608);
      local_40 = (undefined4 *)0x6b11ca;
      FUN_0040d0a8(param_2,&local_78);
      local_40 = (undefined4 *)0x6b11d7;
      FUN_004055a4(&local_78,s__sale_price_006b1618);
      local_40 = (undefined4 *)0x6b11e2;
      FUN_00405b74(&local_74,local_78);
      local_40 = (undefined4 *)0x6b11f1;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_74);
    }
    else if (iVar2 == 2) {
      local_40 = (undefined4 *)0x6b1203;
      FUN_0040d0a8(param_2,&local_84);
      local_40 = (undefined4 *)0x6b1210;
      FUN_004055a4(&local_84,s__oname_006b15f8);
      local_40 = (undefined4 *)0x6b121b;
      FUN_00405b74(&local_80,local_84);
      local_40 = (undefined4 *)0x6b122d;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))(*(int **)PTR_DAT_00787528,local_80,&local_7c)
      ;
      local_40 = (undefined4 *)0x6b1238;
      FUN_00405564(&local_10,local_7c);
      local_40 = (undefined4 *)0x6b1245;
      FUN_00405374(local_54 + 0x40,&DAT_006b162c);
      local_40 = (undefined4 *)0x6b1252;
      FUN_0040d0a8(param_2,&local_8c);
      local_40 = (undefined4 *)0x6b1262;
      FUN_004055a4(&local_8c,s__sale_price_006b1618);
      local_40 = (undefined4 *)0x6b1273;
      FUN_00405b74(&local_88,local_8c);
      local_40 = (undefined4 *)0x6b1285;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_88);
    }
    else if (iVar2 == 3) {
      local_40 = (undefined4 *)0x6b129a;
      FUN_0040d0a8(param_2,&local_98);
      local_40 = (undefined4 *)0x6b12aa;
      FUN_004055a4(&local_98,s__oname_006b15f8);
      local_40 = (undefined4 *)0x6b12bb;
      FUN_00405b74(&local_94,local_98);
      local_40 = (undefined4 *)0x6b12d3;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))(*(int **)PTR_DAT_00787528,local_94,&local_90)
      ;
      local_40 = (undefined4 *)0x6b12e1;
      FUN_00405564(&local_10,local_90);
      local_40 = (undefined4 *)0x6b12ee;
      FUN_00405374(local_54 + 0x40,&DAT_006b163c);
      local_40 = (undefined4 *)0x6b12fb;
      FUN_0040d0a8(param_2,&local_a0);
      local_40 = (undefined4 *)0x6b130b;
      FUN_004055a4(&local_a0,s__sale_price_006b1618);
      local_40 = (undefined4 *)0x6b131c;
      FUN_00405b74(&local_9c,local_a0);
      local_40 = (undefined4 *)0x6b132e;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_9c);
    }
    else if (iVar2 == 4) {
      local_40 = (undefined4 *)0x6b1343;
      FUN_0040d0a8(param_2,&local_ac);
      local_40 = (undefined4 *)0x6b1353;
      FUN_004055a4(&local_ac,s__oname_006b15f8);
      local_40 = (undefined4 *)0x6b1364;
      FUN_00405b74(&local_a8,local_ac);
      local_40 = (undefined4 *)0x6b137c;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))(*(int **)PTR_DAT_00787528,local_a8,&local_a4)
      ;
      local_40 = (undefined4 *)0x6b138a;
      FUN_00405564(&local_10,local_a4);
      local_40 = (undefined4 *)0x6b1397;
      FUN_00405374(local_54 + 0x40,&DAT_006b164c);
      local_40 = (undefined4 *)0x6b13a4;
      FUN_0040d0a8(param_2,&local_b4);
      local_40 = (undefined4 *)0x6b13b4;
      FUN_004055a4(&local_b4,s__sale_price_006b1618);
      local_40 = (undefined4 *)0x6b13c5;
      FUN_00405b74(&local_b0,local_b4);
      local_40 = (undefined4 *)0x6b13d7;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_b0);
    }
    local_40 = &local_b8;
    local_d8 = local_10;
    local_d4 = 0xb;
    local_d0 = 0;
    local_cc = 0;
    local_c4 = 0xb;
    local_c0 = 0;
    local_bc = 0;
    local_44 = 0x6b1435;
    FUN_0040e878(&DAT_006b165c,&local_d8,3);
    local_40 = (undefined4 *)0x6b144a;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_b8,0xff);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)piStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006b1565;
  puStack_2c = (undefined1 *)0x6b147b;
  FUN_00405300(&local_b8,2,puVar1);
  puStack_2c = (undefined1 *)0x6b1486;
  FUN_004059e8(&local_b0);
  puStack_2c = (undefined1 *)0x6b1491;
  FUN_004052dc(&local_ac);
  puStack_2c = (undefined1 *)0x6b14a1;
  FUN_00405a00(&local_a8,2);
  puStack_2c = (undefined1 *)0x6b14ac;
  FUN_004052dc(&local_a0);
  puStack_2c = (undefined1 *)0x6b14b7;
  FUN_004059e8(&local_9c);
  puStack_2c = (undefined1 *)0x6b14c2;
  FUN_004052dc(&local_98);
  puStack_2c = (undefined1 *)0x6b14d2;
  FUN_00405a00(&local_94,2);
  puStack_2c = (undefined1 *)0x6b14dd;
  FUN_004052dc(&local_8c);
  puStack_2c = (undefined1 *)0x6b14e8;
  FUN_004059e8(&local_88);
  puStack_2c = (undefined1 *)0x6b14f0;
  FUN_004052dc(&local_84);
  puStack_2c = (undefined1 *)0x6b14fd;
  FUN_00405a00(&local_80,2);
  puStack_2c = (undefined1 *)0x6b1505;
  FUN_004052dc(&local_78);
  puStack_2c = (undefined1 *)0x6b150d;
  FUN_004059e8(&local_74);
  puStack_2c = (undefined1 *)0x6b1515;
  FUN_004052dc(&local_70);
  puStack_2c = (undefined1 *)0x6b1522;
  FUN_00405a00(&local_6c,2);
  puStack_2c = (undefined1 *)0x6b152a;
  FUN_004052dc(&local_64);
  puStack_2c = (undefined1 *)0x6b1537;
  FUN_00405a00(&local_60,3);
  puStack_2c = (undefined1 *)0x6b1545;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_2c = (undefined1 *)0x6b154d;
  FUN_00407300(local_54 + 0x3c);
  puStack_2c = (undefined1 *)0x6b155a;
  FUN_00405300(local_54 + 0x40,3);
  return;
}

