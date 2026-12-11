// rea decompile_all
// name: FUN_005ebc68
// address: 0x5ebc68
// body: available
// range: 0x5ebc68-0x5ebe79 inclusive
// range: 0x5ebe81-0x5ebeb4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ebc92 (push 0x5ebeb5 followed by fs-segment stack chaining); handler 0x5ebeb5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ebce2 (push 0x5ebe7a followed by fs-segment stack chaining); handler 0x5ebe7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ebc68(int param_1,undefined4 param_2,int *param_3,undefined4 param_4,code *param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined4 local_20;
  int *local_1c;
  undefined4 local_18;
  int local_14;
  undefined1 local_d;
  int *local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_c = (int *)0x0;
  local_8 = 0;
  puStack_34 = &LAB_005ebeb5;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_d = 0;
  puStack_3c = (undefined1 *)0x5ebca7;
  local_1c = param_3;
  local_18 = param_2;
  local_14 = param_1;
  iVar2 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
  if (iVar2 != 0) {
    iVar2 = iVar2 + 0x1c;
  }
  puStack_3c = (undefined1 *)0x5ebcb8;
  FUN_00407318(&local_c,iVar2);
  puStack_3c = (undefined1 *)0x5ebcc6;
  iVar2 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
  if (iVar2 != 0) {
    iVar2 = iVar2 + 0x1c;
  }
  puStack_3c = (undefined1 *)0x5ebcd7;
  FUN_00407318(&local_8,iVar2);
  puStack_40 = &LAB_005ebe7a;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x38))(local_c,&PTR_DAT_005ebecc,*local_c,1,0);
  (**(code **)(*local_c + 0x38))(local_c,&PTR_DAT_005ebed8,*local_c,2,0);
  (**(code **)(*local_c + 0x38))(local_c,u_float_005ebee4,*local_c,3,0);
  (**(code **)(*local_c + 0x38))(local_c,u_number_005ebef4,*local_c,4,0);
  (**(code **)(*local_c + 0x38))(local_c,u_text_005ebf08,*local_c,5,0);
  (**(code **)(*local_c + 0x38))(local_c,u_bool_005ebf18,*local_c,6,0);
  (**(code **)(*local_c + 0x38))(local_c,&DAT_005ebf28,*local_c,7,0);
  (**(code **)(*local_c + 0x38))(local_c,&DAT_005ebf34,*local_c,8,0);
  uVar7 = 9;
  (**(code **)(*local_c + 0x38))(local_c,u_scalar_005ebf40);
  uVar6 = 10;
  (**(code **)(*local_c + 0x38))(local_c,&PTR_LAB_006e005d_4_005ebf54,*local_c,10,0);
  cVar1 = FUN_005e5b38(local_1c,6);
  if (cVar1 != '\0') {
    iVar2 = (**(code **)(*local_1c + 0x90))();
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar4 = 0;
      do {
        uVar3 = (**(code **)(*local_1c + 0x90))();
        FUN_005ecadc(uVar3,iVar4,&local_20);
        cVar1 = FUN_005e5b38(local_20,5);
        if (cVar1 == '\0') {
          if (param_5 != (code *)0x0) {
            (*param_5)(param_4,0,0);
          }
          FUN_00404cfc();
          goto LAB_005ebe81;
        }
        puVar5 = (undefined1 *)((int)register0x00000010 + -4);
        uVar3 = (**(code **)(*local_1c + 0x90))();
        FUN_005ecadc(uVar3,iVar4,&local_24,puVar5);
        FUN_005ea298(local_24);
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  cVar1 = FUN_005e5b38(local_18,5);
  if (cVar1 != '\0') {
    FUN_005ea298(local_18);
    iVar2 = local_14;
    if (local_14 != 0) {
      iVar2 = local_14 + 0x1c;
    }
    local_d = FUN_005eb060(iVar2,local_18,0,(int)register0x00000010 + -4);
    *in_FS_OFFSET = uVar6;
    FUN_00407300(&local_c,uVar6,uVar7,0x5ebe81);
    FUN_00407300(&local_8);
    return;
  }
  if (param_5 != (code *)0x0) {
    (*param_5)(param_4,0,0);
  }
  FUN_00404cfc();
LAB_005ebe81:
  *in_FS_OFFSET = 0;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,2,&LAB_005ebebc);
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

