// rea decompile_all
// name: FUN_005a81ac
// address: 0x5a81ac
// body: available
// range: 0x5a81ac-0x5a82bd inclusive
// range: 0x5a82de-0x5a8319 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a81e3 (push 0x5a831a followed by fs-segment stack chaining); handler 0x5a831a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a8250 (push 0x5a82be followed by fs-segment stack chaining); handler 0x5a82be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a81ac(int *param_1,int *param_2,char param_3,undefined4 param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  byte local_d;
  int *local_c;
  undefined4 local_8;
  
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_2c = (undefined1 *)0x5a81d0;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_5);
  puStack_2c = (undefined1 *)0x5a81d8;
  FUN_00407374(param_4);
  puStack_30 = &LAB_005a831a;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = &local_14;
  puStack_3c = (undefined1 *)0x5a81fd;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597ba0(param_5,local_8[0x33],3);
  puStack_38 = (undefined4 *)0x5a8208;
  FUN_00407318(&param_5,local_14);
  puStack_38 = &local_18;
  puStack_3c = (undefined1 *)0x5a821f;
  FUN_00597ba0(param_4,local_8[0x34],1);
  puStack_38 = (undefined4 *)0x5a822a;
  FUN_00407318(&param_4,local_18);
  puStack_38 = (undefined4 *)0x5a8232;
  local_d = FUN_005aa0a8(local_8);
  local_d = local_d ^ 1;
  if (local_d != 0) {
    puStack_38 = (undefined4 *)0x5a8245;
    FUN_005aa194(local_8);
  }
  puStack_3c = &LAB_005a82be;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined4 *)((int)register0x00000010 + -4);
  if (param_3 != '\0') {
    puStack_38 = (undefined4 *)((int)register0x00000010 + -4);
    uVar2 = (**(code **)(*local_c + 0x14))();
    FUN_005a80a8(local_8,uVar2,1);
  }
  iVar3 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(*local_c + 0xc))(local_c,iVar4,&local_1c,param_4);
      (**(code **)(*local_8 + 0x94))(local_8,local_1c,param_5);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  if (local_d != 0) {
    (**(code **)(*local_8 + 200))();
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_005a8321;
  puStack_30 = (undefined1 *)0x5a82f3;
  FUN_004052dc(&local_1c,uStack_34,puVar1);
  puStack_30 = (undefined1 *)0x5a8306;
  FUN_00405f54(&local_18,PTR_DAT_00595348,2);
  puStack_30 = (undefined1 *)0x5a8319;
  FUN_00405f54(&param_4,PTR_DAT_00595348,2);
  return;
}

