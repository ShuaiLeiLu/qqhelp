// rea decompile_all
// name: FUN_004e5c98
// address: 0x4e5c98
// body: available
// range: 0x4e5c98-0x4e5e5a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e5cc7 (push 0x4e5e5b followed by fs-segment stack chaining); handler 0x4e5e5b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004e5c98(int *param_1,char param_2,int param_3,undefined1 param_4,undefined4 *param_5,
                 int param_6,int param_7)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  int extraout_ECX;
  undefined1 extraout_DL;
  undefined4 extraout_EDX;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_c;
  undefined1 local_5;
  
  local_c = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_2c = (undefined1 *)0x4e5cb2;
    param_1 = (int *)FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_30 = &LAB_004e5e5b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  param_1[0x15] = param_3;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)PTR_DAT_007876b8 != 0) {
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    if (param_7 != 0) {
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      cVar3 = FUN_00404544(*(undefined4 *)(param_7 + 0x48),PTR_PTR_0052e690);
      if ((cVar3 != '\0') && (*(char *)(*(int *)(param_7 + 0x48) + 0x68) == '\0'))
      goto LAB_004e5d48;
    }
    cVar3 = FUN_00404544(param_1,PTR_PTR_004d558c);
    bVar5 = cVar3 == '\0';
    if (bVar5) {
      FUN_004056e8(param_5[1],s_DIALOG_004e5e8c);
      if ((!bVar5) && (DAT_0078cb74 == '\0')) {
        (**(code **)PTR_DAT_00786bf4)();
      }
    }
  }
LAB_004e5d48:
  param_1[0x1c] = 0;
  param_1[0x16] = param_6;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  if (param_7 == 0) {
    *(undefined1 *)((int)param_1 + 0x69) = 1;
    (**(code **)(*param_1 + 0x14))();
    if (param_5[1] != 0) {
      FUN_0056e244(param_1[0x1b],param_5[1]);
    }
    iVar1 = param_1[0x1b];
    *(undefined4 *)(iVar1 + 0x44) = *param_5;
    uVar4 = *param_5;
    *(undefined4 *)(iVar1 + 0x48) = uVar4;
    FUN_0056e0fc(iVar1,CONCAT31((int3)((uint)uVar4 >> 8),*(undefined1 *)(param_5 + 2)) ^ 1);
    FUN_0056e0d8(param_1[0x1b],
                 CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)((int)param_5 + 9)) ^ 1);
  }
  else {
    param_1[0x1b] = param_7;
  }
  if ((*PTR_PTR_00787098 == '\0') && (*(char *)(param_1[0x1b] + 0xc) == '\0')) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  FUN_0056e0fc(param_1[0x1b],uVar4);
  param_1[0x1d] = 0;
  *(char *)(param_1 + 1) = DAT_0078cb74;
  (**(code **)(*param_1 + 8))();
  *(undefined1 *)((int)param_1 + 0x5d) = 0;
  FUN_004f9234(param_3,&local_c);
  FUN_00405564(param_1 + 2,local_c);
  cVar3 = FUN_00404544(param_1,PTR_PTR_004d53fc);
  if (cVar3 == '\0') {
    FUN_004d7758(param_1,param_3);
  }
  else {
    FUN_004d7828(param_1,param_3,param_4);
  }
  if (*(int *)(param_1[0x1b] + 0x44) != 0) {
    param_1[0x10] = *(int *)(*(int *)(param_1[0x1b] + 0x44) + 0x50);
    *(uint *)(*(int *)(param_1[0x1b] + 0x44) + 0x50) =
         *(uint *)(*(int *)(param_1[0x1b] + 0x44) + 0x50) | _DAT_004e5e98;
  }
  (**(code **)*param_1)();
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004e5e62;
  puStack_30 = (undefined1 *)0x4e5e5a;
  FUN_004059e8(&local_c,uStack_34,puVar2);
  return;
}

