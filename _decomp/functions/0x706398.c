// rea decompile_all
// name: FUN_00706398
// address: 0x706398
// body: available
// range: 0x706398-0x70651e inclusive
// range: 0x706529-0x706577 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7063d7 (push 0x706578 followed by fs-segment stack chaining); handler 0x706578 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7063e5 (push 0x70651f followed by fs-segment stack chaining); handler 0x70651f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00706398(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar3;
  int *in_FS_OFFSET;
  undefined4 *puVar4;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_78 = (int *)0x0;
  local_7c = (int *)0x0;
  local_70 = (int *)0x0;
  local_74 = (int *)0x0;
  local_6c = (int *)0x0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_8c = (undefined1 *)0x7063cc;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00706578;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  puStack_9c = &LAB_0070651f;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MyItems_007065ec,
               s_http___farm_qzone_qq_com_cgi_bin_00706590);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puVar4 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x2a),local_64,puVar4,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  iVar1 = (**(code **)(*local_10 + 0x34))(local_10,u_code_007065f8);
  if ((extraout_EDX == 0) && (iVar1 == 1)) {
    (**(code **)(*local_10 + 0x24))(local_10,u_items_00706608,&local_6c);
    iVar1 = (**(code **)(*local_6c + 0x90))();
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        (**(code **)(*local_10 + 0x24))(local_10,u_items_00706608,&local_74);
        uVar2 = (**(code **)(*local_74 + 0x90))();
        FUN_005ecadc(uVar2,iVar3,&local_70);
        uVar2 = (**(code **)(*local_70 + 0x34))(local_70,u_itemId_00706618);
        local_14 = FUN_007067f4(local_8,uVar2);
        if (local_14 != 0) {
          (**(code **)(*local_10 + 0x24))(local_10,u_items_00706608,&local_7c);
          uVar2 = (**(code **)(*local_7c + 0x90))();
          FUN_005ecadc(uVar2,iVar3,&local_78);
          uVar2 = (**(code **)(*local_78 + 0x34))(local_78,u_validTime_0070662c);
          *(undefined4 *)(local_14 + 0x1c) = uVar2;
        }
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  iVar1 = iStack_a0;
  *in_FS_OFFSET = (int)puVar4;
  iStack_a0 = 0x706531;
  FUN_00407300(&local_10,puVar4,iVar1);
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_0070657f;
  puStack_98 = (undefined1 *)0x706551;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,5);
  puStack_98 = (undefined1 *)0x706559;
  FUN_004059e8(&local_68);
  puStack_98 = (undefined1 *)0x706567;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x70656f;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x706577;
  FUN_004052dc(&local_c);
  return;
}

