// rea decompile_all
// name: FUN_004ad934
// address: 0x4ad934
// body: available
// range: 0x4ad934-0x4adad4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ad95c (push 0x4adad5 followed by fs-segment stack chaining); handler 0x4adad5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ad934(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4,
                 undefined1 *param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8,
                 undefined2 param_9)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *local_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 uStack_14;
  undefined2 local_10;
  undefined2 local_e;
  undefined4 local_c;
  undefined4 local_8;
  
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_14 = 9;
  do {
    local_c = 0;
    uStack_14 = uStack_14 + -1;
  } while (uStack_14 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_004adad5;
  local_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = param_5;
  local_34 = param_4;
  local_38 = (undefined1 *)0x4ad973;
  local_8 = uStack_14;
  FUN_0040ff18((int)&local_8 + 2,&local_8,(int)&local_c + 2);
  local_30 = param_5;
  local_34 = param_4;
  local_38 = (undefined1 *)((int)&uStack_14 + 2);
  local_3c = (undefined1 *)0x4ad98b;
  FUN_0040fc30(&local_c,&local_e,&local_10);
  local_34 = (undefined1 *)0x4ad99a;
  local_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004ad8e0(CONCAT22(extraout_var,local_8._2_2_),param_1,&local_24);
  puVar1 = local_30;
  local_30 = local_24;
  local_34 = (undefined1 *)0x4ad9ae;
  FUN_004054c4(&local_28,*PTR_DAT_00786898,puVar1);
  local_34 = local_28;
  local_3c = (undefined1 *)0x4ad9c0;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004ad8e0(CONCAT22(extraout_var_00,(undefined2)local_8),param_2,&local_2c);
  puVar1 = local_38;
  local_38 = local_2c;
  local_3c = (undefined1 *)0x4ad9d4;
  FUN_004054c4(&local_30,*PTR_DAT_00786898,puVar1);
  local_3c = local_30;
  local_44 = (undefined1 *)0x4ad9e6;
  local_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004ad8e0(CONCAT22(extraout_var_01,local_c._2_2_),0,&local_34);
  local_40 = local_34;
  local_44 = &LAB_004adaf0;
  local_4c = (undefined1 *)0x4ada00;
  local_48 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004ad8e0(CONCAT22(extraout_var_02,(undefined2)local_c),CONCAT22(extraout_var_06,param_9),
               &local_38);
  puVar1 = local_48;
  local_48 = local_38;
  local_4c = (undefined1 *)0x4ada14;
  FUN_004054c4(&local_3c,*PTR_DAT_0078648c,puVar1);
  local_4c = local_3c;
  local_54 = (undefined1 *)0x4ada28;
  local_50 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004ad8e0(CONCAT22(extraout_var_03,local_e),CONCAT22(extraout_var_07,param_8),&local_40);
  puVar1 = local_50;
  local_50 = local_40;
  local_54 = (undefined1 *)0x4ada3c;
  FUN_004054c4(&local_44,*PTR_DAT_0078648c,puVar1);
  local_54 = local_44;
  FUN_004ad8e0(CONCAT22(extraout_var_04,local_10),CONCAT22(extraout_var_08,param_7),&local_48);
  FUN_004054c4(&local_4c,*PTR_DAT_0078765c,puVar5,local_48);
  FUN_004ad8e0(CONCAT22(extraout_var_05,uStack_14._2_2_),CONCAT22(extraout_var_09,param_6),&local_50
               ,(int)register0x00000010 + -4,local_4c);
  puVar5 = local_50;
  FUN_0040565c((int)register0x00000010 + -0x20,0xd,puVar4);
  iVar3 = (int)register0x00000010 + -0x1c;
  uVar2 = 0;
  FUN_004077e0(PTR_LAB_00786590,&local_54);
  FUN_0041251c(PTR_DAT_0040c0b4,1,local_54,uVar2,iVar3);
  FUN_00404c50();
  *in_FS_OFFSET = uVar2;
  FUN_00405300(&local_54,0xe,puVar5,&LAB_004adadc);
  return;
}

