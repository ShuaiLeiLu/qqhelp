// rea decompile_all
// name: FUN_006ddc70
// address: 0x6ddc70
// body: available
// range: 0x6ddc70-0x6ddde8 inclusive
// range: 0x6dddf3-0x6dde5b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddc8e (push 0x6dde5c followed by fs-segment stack chaining); handler 0x6dde5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddc9c (push 0x6ddde9 followed by fs-segment stack chaining); handler 0x6ddde9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ddc70(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 unaff_EBX;
  int iVar6;
  undefined4 unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_34;
  int *local_30;
  undefined1 *local_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = (int *)&LAB_006dde5c;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = (int *)&LAB_006ddde9;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  uVar2 = FUN_00589780(uVar2,s_flybirdTreeJSON_006dde74);
  FUN_00589674(uVar2,&local_10);
  FUN_00405564(&local_8,local_10);
  FUN_00405b74((int)register0x00000010 + -0x14,local_8);
  FUN_005e5b04(unaff_EBX,&local_c);
  FUN_005e5b04(&DAT_006dde88,(int)register0x00000010 + -0x18);
  FUN_00407318(&DAT_0078dbe4,unaff_ESI);
  iVar3 = (**(code **)(*local_c + 0x90))();
  iVar3 = *(int *)(iVar3 + 8);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      uVar2 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar2,iVar6,(int)register0x00000010 + -0x1c);
      uVar4 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_slot_006dde94);
      uVar2 = extraout_EDX;
      uVar5 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar5,iVar6,&local_24,uVar4,uVar2);
      (**(code **)(*local_24 + 0x4c))(local_24,&PTR_LAB_006ddea4,&local_20);
      FUN_00405ba0(&local_20,u__slot_006ddeb0);
      (**(code **)(*DAT_0078dbe4 + 0x38))(DAT_0078dbe4,local_20);
      uVar2 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar2,iVar6,&local_28);
      uVar4 = (**(code **)(*local_28 + 0x34))(local_28,u_lvlup_power_006ddec0);
      uVar2 = extraout_EDX_00;
      uVar5 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar5,iVar6,&local_30,uVar4,uVar2);
      (**(code **)(*local_30 + 0x4c))(local_30,&PTR_LAB_006ddea4,&local_2c);
      FUN_00405ba0(&local_2c,u__lvlup_power_006ddedc);
      (**(code **)(*DAT_0078dbe4 + 0x38))(DAT_0078dbe4,local_2c);
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = local_20;
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006dde63;
  local_24 = (int *)0x6dde08;
  FUN_00407300(&local_30,local_28,puVar1);
  local_24 = (int *)0x6dde10;
  FUN_004059e8(&local_2c);
  local_24 = (int *)0x6dde23;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6dde2b;
  FUN_004059e8(&local_20);
  local_24 = (int *)0x6dde3e;
  FUN_00405f54((int)register0x00000010 + -0x1c,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6dde4b;
  FUN_00405a00((int)register0x00000010 + -0x14,2);
  local_24 = (int *)0x6dde53;
  FUN_00407300(&local_c);
  local_24 = (int *)0x6dde5b;
  FUN_004052dc(&local_8);
  return;
}

