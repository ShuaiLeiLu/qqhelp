// rea decompile_all
// name: FUN_006de4b8
// address: 0x6de4b8
// body: available
// range: 0x6de4b8-0x6de6b3 inclusive
// range: 0x6de6be-0x6de751 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6de4d5 (push 0x6de752 followed by fs-segment stack chaining); handler 0x6de752 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6de4e3 (push 0x6de6b4 followed by fs-segment stack chaining); handler 0x6de6b4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006de4b8(void)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EBX;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int *local_44;
  undefined4 local_40;
  int *local_3c;
  int *local_38;
  undefined1 *local_34;
  int *local_30;
  int *local_2c;
  undefined1 *local_28;
  int *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 8;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_006de752;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = (int *)&LAB_006de6b4;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (undefined1 *)0x6de4f1;
  uVar4 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  local_34 = (undefined1 *)0x6de4fb;
  uVar4 = FUN_00589780(uVar4,s_eachspriteConfig_006de76c);
  local_34 = (undefined1 *)0x6de503;
  FUN_00589674(uVar4,(int)register0x00000010 + -0x10);
  local_34 = (undefined1 *)0x6de50e;
  FUN_00405564(&local_8,unaff_EBX);
  local_34 = (undefined1 *)0x6de519;
  FUN_00405b74((int)register0x00000010 + -0x14,local_8);
  local_34 = (undefined1 *)0x6de524;
  FUN_005e5b04(unaff_ESI,&local_c);
  local_34 = (undefined1 *)0x6de534;
  (**(code **)(*local_c + 0x24))(local_c,u_elfin_006de784,(int)register0x00000010 + -0x18);
  local_34 = (undefined1 *)0x6de53f;
  FUN_00407318(&local_c,unaff_EDI);
  local_34 = (undefined1 *)0x6de54c;
  FUN_005e5b04(&DAT_006de794,&local_1c);
  local_34 = (undefined1 *)0x6de559;
  FUN_00407318(&DAT_0078dbd8,local_1c);
  local_34 = (undefined1 *)0x6de564;
  iVar5 = (**(code **)(*local_c + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      local_34 = (undefined1 *)0x6de57e;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x6de588;
      FUN_005ecadc(uVar4,iVar6,&local_24);
      local_34 = (undefined1 *)0x6de598;
      (**(code **)(*local_24 + 0x4c))(local_24,u_name_006de7a0,&local_20);
      local_34 = local_20;
      local_38 = (int *)0x6de5a7;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x6de5b1;
      FUN_005ecadc(uVar4,iVar6,&local_2c);
      local_38 = (int *)0x6de5c1;
      (**(code **)(*local_2c + 0x4c))(local_2c,&DAT_006de7b0,&local_28);
      local_38 = (int *)0x6de5ce;
      FUN_00405ba0(&local_28,u__name_006de7bc);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x6de5dc;
      (**(code **)(*DAT_0078dbd8 + 0x50))(DAT_0078dbd8,local_28,puVar3);
      local_34 = (undefined1 *)0x6de5e7;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x6de5f1;
      FUN_005ecadc(uVar4,iVar6,&local_30);
      local_34 = (undefined1 *)0x6de5fe;
      local_34 = (undefined1 *)(**(code **)(*local_30 + 0x2c))(local_30,u_isShow_006de7cc);
      local_38 = (int *)0x6de60a;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x6de614;
      FUN_005ecadc(uVar4,iVar6,&local_38);
      piVar2 = local_38;
      iVar1 = *local_38;
      local_38 = (int *)0x6de624;
      (**(code **)(iVar1 + 0x4c))(piVar2,&DAT_006de7b0,&local_34);
      local_38 = (int *)0x6de631;
      FUN_00405ba0(&local_34,u__isShow_006de7e0);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x6de63f;
      (**(code **)(*DAT_0078dbd8 + 0x30))(DAT_0078dbd8,puVar3,puVar3);
      local_34 = (undefined1 *)0x6de64a;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x6de654;
      FUN_005ecadc(uVar4,iVar6,&local_3c);
      local_34 = (undefined1 *)0x6de661;
      local_34 = (undefined1 *)(**(code **)(*local_3c + 0x2c))(local_3c,u_isShop_006de7f4);
      local_38 = (int *)0x6de66d;
      uVar4 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x6de677;
      FUN_005ecadc(uVar4,iVar6,&local_44);
      local_38 = (int *)0x6de687;
      (**(code **)(*local_44 + 0x4c))(local_44,&DAT_006de7b0,&local_40);
      local_38 = (int *)0x6de694;
      FUN_00405ba0(&local_40,u__isShop_006de808);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x6de6a2;
      (**(code **)(*DAT_0078dbd8 + 0x30))(DAT_0078dbd8,local_40,puVar3);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puVar3 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006de75c;
  local_20 = (undefined1 *)0x6de6d3;
  FUN_00407300(&local_44,local_24,puVar3);
  local_20 = (undefined1 *)0x6de6db;
  FUN_004059e8(&local_40);
  local_20 = (undefined1 *)0x6de6ee;
  FUN_00405f54(&local_3c,PTR_DAT_005e53f8,2);
  local_20 = (undefined1 *)0x6de6f6;
  FUN_004059e8(&local_34);
  local_20 = (undefined1 *)0x6de709;
  FUN_00405f54(&local_30,PTR_DAT_005e53f8,2);
  local_20 = (undefined1 *)0x6de711;
  FUN_004059e8(&local_28);
  local_20 = (undefined1 *)0x6de719;
  FUN_00407300(&local_24);
  local_20 = (undefined1 *)0x6de721;
  FUN_004059e8(&local_20);
  local_20 = (undefined1 *)0x6de734;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,2);
  local_20 = (undefined1 *)0x6de741;
  FUN_00405a00((int)register0x00000010 + -0x14,2);
  local_20 = (undefined1 *)0x6de749;
  FUN_00407300(&local_c);
  local_20 = (undefined1 *)0x6de751;
  FUN_004052dc(&local_8);
  return;
}

