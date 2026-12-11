// rea decompile_all
// name: FUN_00700134
// address: 0x700134
// body: available
// range: 0x700134-0x7002b7 inclusive
// range: 0x7002bf-0x7002dd inclusive
// range: 0x7002e8-0x70034b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x700176 (push 0x70034c followed by fs-segment stack chaining); handler 0x70034c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x700184 (push 0x7002de followed by fs-segment stack chaining); handler 0x7002de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x700222 (push 0x7002b8 followed by fs-segment stack chaining); handler 0x7002b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00700134(undefined4 param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined4 *puStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [32];
  int local_44;
  int local_40;
  int local_2c;
  int local_28;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_7c = 0;
  local_74 = 0;
  local_6c = 0;
  local_70 = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_8c = (undefined1 *)0x70016b;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0070034c;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  puStack_9c = &LAB_007002de;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  uStack_a4 = 0x700190;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  cVar2 = FUN_0074179c(param_1,param_2);
  if (cVar2 == '\0') {
    local_40 = param_2 >> 0x1f;
    local_28 = param_3 >> 0x1f;
    uStack_a4 = 0x7001c9;
    local_44 = param_2;
    local_2c = param_3;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SaleCrop_007003b0,
                 s_http___nc__s_qq_com_cgi_bin_cgi__00700364);
    uStack_a4 = 1;
    puStack_a8 = &local_8;
    puStack_ac = (undefined1 *)0x7001dd;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0x1f),local_64);
    puStack_ac = (undefined1 *)0x7001e8;
    FUN_00405b74(&local_68,local_8);
    puStack_ac = (undefined1 *)0x7001f3;
    FUN_005e5b04(local_68,&local_c);
    puStack_ac = (undefined1 *)0x700200;
    iVar3 = FUN_004058e0(&LAB_007003c4,local_8);
    if (0 < iVar3) {
      puStack_ac = (undefined1 *)0x700214;
      local_10 = FUN_0040437c(PTR_PTR_00426744,1);
      puStack_b0 = &LAB_007002b8;
      uStack_b4 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_b4;
      puStack_ac = local_64 + 0x60;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x4c))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_Sale_007003d0,&local_70);
      FUN_00405564(&local_6c,local_70);
      FUN_0042b0d4(local_10,local_6c);
      FUN_0040d0a8(param_2,&local_74);
      FUN_0042afa4(local_10,local_74,0);
      FUN_0042a4a4(local_10,&local_7c);
      FUN_00405b74(&local_78,local_7c);
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x50))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NC_Sale_007003d0,local_78);
      FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
      puVar1 = puStack_ac;
      *in_FS_OFFSET = uStack_b4;
      puStack_ac = (undefined1 *)0x7002bf;
      puStack_b0 = (undefined1 *)0x7002b7;
      FUN_004043ac(local_10,uStack_b4,puVar1);
      return;
    }
    puStack_ac = (undefined1 *)local_c;
    puStack_b0 = (undefined1 *)0x7002d4;
    FUN_006d2aac(PTR_DAT_006cc754,0x1f,local_64);
    puVar1 = puStack_98;
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = (undefined1 *)0x7002f0;
    FUN_00407300(&local_c,uStack_a0,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_a0;
  }
  puVar1 = puStack_8c;
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_00700353;
  puStack_90 = (undefined1 *)0x700305;
  FUN_004052dc(&local_7c,local_94,puVar1);
  puStack_90 = (undefined1 *)0x70030d;
  FUN_004059e8(&local_78);
  puStack_90 = (undefined1 *)0x700315;
  FUN_004052dc(&local_74);
  puStack_90 = (undefined1 *)0x70031d;
  FUN_004059e8(&local_70);
  puStack_90 = (undefined1 *)0x700325;
  FUN_004052dc(&local_6c);
  puStack_90 = (undefined1 *)0x70032d;
  FUN_004059e8(&local_68);
  puStack_90 = (undefined1 *)0x70033b;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x700343;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x70034b;
  FUN_004052dc(&local_8);
  return;
}

