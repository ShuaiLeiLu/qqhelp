// rea decompile_all
// name: FUN_00640458
// address: 0x640458
// body: available
// range: 0x640458-0x640527 inclusive
// range: 0x64052f-0x640554 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64047d (push 0x640555 followed by fs-segment stack chaining); handler 0x640555 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6404ae (push 0x640528 followed by fs-segment stack chaining); handler 0x640528 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640458(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  int iVar6;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  uStack_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_00640555;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined1 *)0x64048c;
  iVar2 = FUN_004058e0(&LAB_0064056c,param_2);
  if (iVar2 == 0) {
    puStack_3c = (undefined1 *)0x640538;
    piVar3 = (int *)FUN_00640668(param_1,param_2);
    puStack_3c = (undefined1 *)0x64053f;
    (**(code **)(*piVar3 + 100))(piVar3,param_3);
    puVar1 = puStack_30;
    *in_FS_OFFSET = uStack_38;
    puStack_30 = &LAB_0064055c;
    puStack_34 = (undefined1 *)0x640554;
    FUN_0041b448(&local_20,uStack_38,puVar1);
    return;
  }
  puStack_3c = (undefined1 *)0x6404a0;
  local_8 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_40 = &LAB_00640528;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00642660(param_1,local_8,param_2);
  local_10 = 0;
  local_c = *(int *)(local_8 + 8) + -1;
  FUN_00421c28(&local_10,1,CONCAT22(extraout_var,0xc),param_3);
  iVar2 = *(int *)(local_8 + 8);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      uVar5 = 1;
      iVar6 = iVar4;
      piVar3 = (int *)FUN_00428d5c(local_8,iVar4);
      (**(code **)(*piVar3 + 100))(piVar3,&local_20,*piVar3,uVar5,iVar6);
      FUN_00421fd0();
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = (undefined1 *)0x64053f;
  puStack_40 = (undefined1 *)0x640527;
  FUN_004043ac(local_8,uStack_44,puVar1);
  return;
}

