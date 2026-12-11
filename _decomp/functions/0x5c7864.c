// rea decompile_all
// name: FUN_005c7864
// address: 0x5c7864
// body: available
// range: 0x5c7864-0x5c79dc inclusive
// range: 0x5c79e4-0x5c79fe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7889 (push 0x5c7a24 followed by fs-segment stack chaining); handler 0x5c7a24 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c78af (push 0x5c79ff followed by fs-segment stack chaining); handler 0x5c79ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c78d9 (push 0x5c79dd followed by fs-segment stack chaining); handler 0x5c79dd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c7864(int param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined *puVar7;
  undefined4 uVar8;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined8 local_2c;
  undefined4 local_20;
  int *local_1c;
  int local_18;
  int local_14;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_20 = 0;
  puStack_44 = &LAB_005c7a24;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_4c = (undefined1 *)0x5c7894;
  local_d = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_005c7bb8(param_1);
  puStack_4c = (undefined1 *)0x5c78a1;
  local_14 = FUN_005c755c(*(undefined4 *)(local_8 + 0x48),0);
  puStack_50 = &LAB_005c79ff;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  if (*(int *)(local_14 + 8) < 1) {
    *in_FS_OFFSET = uStack_54;
    puStack_4c = &LAB_005c7a06;
    puStack_50 = (undefined1 *)0x5c79fe;
    FUN_005c7580(*(undefined4 *)(local_8 + 0x48),0,(int)register0x00000010 + -4);
    return;
  }
  puStack_58 = (undefined1 *)0x5c78cb;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = FUN_0040437c(PTR_PTR_005c5a14,1);
  puStack_5c = &LAB_005c79dd;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  iVar5 = *(int *)(local_14 + 8);
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      local_1c = (int *)FUN_005c5e68(local_14,iVar6);
      cVar2 = (**(code **)(*local_1c + 0x28))(local_1c,local_c,local_d);
      if (cVar2 != '\0') {
        FUN_00428b94(local_18,local_1c);
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (0 < *(int *)(local_18 + 8)) {
    if (1 < *(int *)(local_18 + 8)) {
      FUN_00429070(local_18,FUN_005c7804);
    }
    FUN_0040ffc0();
    local_2c = (double)in_ST0;
    iVar5 = *(int *)(local_18 + 8);
    if (-1 < iVar5 + -1) {
      iVar6 = 0;
      do {
        iVar3 = FUN_005c5e68(local_18,iVar6);
        *(undefined4 *)(iVar3 + 0x40) = (undefined4)local_2c;
        *(undefined4 *)(iVar3 + 0x44) = local_2c._4_4_;
        iVar6 = iVar6 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    piVar4 = (int *)FUN_005c5e68(local_18,0);
    (**(code **)(*piVar4 + 0x24))(piVar4,&local_20);
    iVar5 = *(int *)(local_18 + 8) + -1;
    if (0 < iVar5) {
      iVar6 = 1;
      do {
        puVar7 = &DAT_005c7a3c;
        uVar8 = local_20;
        piVar4 = (int *)FUN_005c5e68(local_18,iVar6);
        (**(code **)(*piVar4 + 0x24))(piVar4,&local_30,*piVar4,puVar7,uVar8);
        FUN_0040565c(&local_20,3);
        iVar6 = iVar6 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    FUN_005c43e8(param_4,s_Cookie_005c7a48,local_20);
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = (undefined1 *)0x5c79e4;
  puStack_5c = (undefined1 *)0x5c79dc;
  FUN_004043ac(local_18,uStack_60,puVar1);
  return;
}

