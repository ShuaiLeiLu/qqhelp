// rea decompile_all
// name: FUN_005eaa3c
// address: 0x5eaa3c
// body: available
// range: 0x5eaa3c-0x5eab98 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eaa7e (push 0x5eab99 followed by fs-segment stack chaining); handler 0x5eab99 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005eaa3c(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = 0;
  local_20 = 0;
  local_24 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_30 = (undefined1 *)0x5eaa63;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_1);
  puStack_30 = (undefined1 *)0x5eaa6b;
  FUN_00407374(local_c);
  puStack_30 = (undefined1 *)0x5eaa73;
  FUN_00405e18(&local_10);
  puStack_34 = &LAB_005eab99;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  bVar1 = false;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005ea07c(u_enum_005eaba8,local_c,&local_14);
  cVar4 = FUN_005e5b5c(local_14);
  if (cVar4 == '\0') {
    bVar1 = true;
  }
  else {
    if (cVar4 != '\x06') {
      if (*(int *)(param_4 + 0xc) != 0) {
        (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),0,0);
      }
      goto LAB_005eab53;
    }
    iVar5 = (**(code **)(*local_14 + 0x90))();
    iVar5 = *(int *)(iVar5 + 8);
    if (-1 < iVar5 + -1) {
      uVar7 = iVar5 == 0;
      local_18 = 0;
      do {
        (**(code **)(*local_8 + 0x8c))(local_8,&local_1c);
        uVar3 = local_1c;
        uVar6 = (**(code **)(*local_14 + 0x90))();
        FUN_005ecadc(uVar6,local_18,&local_24);
        (**(code **)(*local_24 + 0x8c))(local_24,&local_20);
        FUN_00405cb0(uVar3,local_20);
        if ((bool)uVar7) goto LAB_005eab53;
        local_18 = local_18 + 1;
        iVar5 = iVar5 + -1;
        uVar7 = iVar5 == 0;
      } while (!(bool)uVar7);
    }
  }
  if ((!bVar1) && (*(int *)(param_4 + 0xc) != 0)) {
    (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),6,local_10);
  }
LAB_005eab53:
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005eaba0;
  puStack_34 = (undefined1 *)0x5eab68;
  FUN_00407300(&local_24,uStack_38,puVar2);
  puStack_34 = (undefined1 *)0x5eab75;
  FUN_00405a00(&local_20,2);
  puStack_34 = (undefined1 *)0x5eab7d;
  FUN_00407300(&local_14);
  puStack_34 = (undefined1 *)0x5eab85;
  FUN_004059e8(&local_10);
  puStack_34 = (undefined1 *)0x5eab98;
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

