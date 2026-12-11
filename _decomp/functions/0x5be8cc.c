// rea decompile_all
// name: FUN_005be8cc
// address: 0x5be8cc
// body: available
// range: 0x5be8cc-0x5bea64 inclusive
// range: 0x5bea6c-0x5bea86 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5be8fa (push 0x5bea87 followed by fs-segment stack chaining); handler 0x5bea87 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5be91e (push 0x5bea65 followed by fs-segment stack chaining); handler 0x5bea65 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005be8cc(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
                 undefined1 param_5,undefined4 param_6)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int unaff_EBX;
  int iVar4;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar5;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 auStack_12 [14];
  
  local_24 = auStack_12 + 0xe;
  iVar3 = 4;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  LOCK();
  UNLOCK();
  local_28 = &LAB_005bea87;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  puStack_30 = (undefined1 *)0x5be904;
  FUN_004052dc(param_4);
  puStack_30 = (undefined1 *)0x5be910;
  piVar1 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_34 = &LAB_005bea65;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = auStack_12 + 0xe;
  FUN_005be484(param_1,piVar1,param_5);
  FUN_0042bab0(piVar1,0);
  iVar3 = FUN_0059aab8(piVar1,param_2,0);
  if (iVar3 < 0) {
    FUN_004052dc(param_6);
  }
  else {
    (**(code **)(*piVar1 + 0xc))(piVar1,iVar3,auStack_12 + -10);
    FUN_00405330(param_6,unaff_ESI);
    FUN_00597884(param_6,&DAT_005beaa0,1,auStack_12 + -0xe,1);
  }
  FUN_0040ca88(0,auStack_12 + -6);
  if (unaff_EBX == 0) {
    if (iVar3 < 0) {
      FUN_00405330(param_4,param_1);
      FUN_00404cfc();
      puVar5 = local_24;
      *in_FS_OFFSET = local_2c;
      local_24 = &LAB_005bea8e;
      local_28 = (undefined1 *)0x5bea86;
      FUN_00405300(&local_2c,6,puVar5);
      return;
    }
    (**(code **)(*piVar1 + 0x48))(piVar1,iVar3);
  }
  else if (iVar3 < 0) {
    FUN_0059a910(piVar1,param_2,unaff_EBX);
  }
  else {
    FUN_0042b374(piVar1,iVar3,unaff_EBX);
  }
  FUN_005be2d4(param_1,param_4);
  if (*param_4 != 0) {
    iVar3 = (**(code **)(*piVar1 + 0x14))();
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        FUN_0042a698(piVar1,iVar4,&local_24,&DAT_005beaac,*param_4);
        puVar5 = auStack_12 + 0xe;
        uVar2 = (**(code **)(*piVar1 + 0x18))
                          (piVar1,iVar4,*piVar1,auStack_12 + 0xe,&DAT_005beaa0,local_24);
        FUN_0059aadc(piVar1,iVar4,&local_2c);
        FUN_005be740(local_2c,uVar2,&local_28);
        FUN_0040565c(param_4,5,puVar5,local_28);
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  puVar5 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x5bea6c;
  puStack_34 = (undefined1 *)0x5bea64;
  FUN_004043ac(piVar1,uStack_38,puVar5);
  return;
}

