// rea decompile_all
// name: FUN_0042e45c
// address: 0x42e45c
// body: available
// range: 0x42e45c-0x42e4f7 inclusive
// range: 0x42e53c-0x42e764 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42e48b (push 0x42e765 followed by fs-segment stack chaining); handler 0x42e765 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042e45c(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined2 uVar6;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  int local_18;
  undefined1 *local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_40 = &LAB_0042e765;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (param_3[2] == 0) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (**(char **)*param_3 == '\a') {
      uVar4 = FUN_004247ec(param_2,param_3);
      cVar2 = FUN_00404544(uVar4,PTR_PTR_0042712c);
      puVar1 = puStack_3c;
      if ((cVar2 != '\0') &&
         (iVar5 = FUN_004247ec(local_c,local_10), puVar1 = puStack_3c,
         (*(byte *)(iVar5 + 0x24) & 4) != 0)) goto LAB_0042e4d8;
    }
    puStack_3c = puVar1;
    FUN_0042ce30(PTR_PTR_00787220);
    puVar1 = puStack_3c;
  }
LAB_0042e4d8:
  puStack_3c = puVar1;
  local_14 = *(undefined1 **)*local_10;
  switch(*local_14) {
  case 1:
    cVar2 = FUN_0042d348(local_8);
    if (cVar2 == '\a') {
      FUN_0042ddb8(local_8,&local_20);
      FUN_0042e2b8(local_c,local_10,local_20);
    }
    else {
      uVar4 = FUN_0042deb8(local_8);
      FUN_00424860(local_c,local_10,uVar4);
    }
    break;
  case 2:
    uVar3 = FUN_0042d408(local_8);
    FUN_00424860(local_c,local_10,uVar3);
    break;
  case 3:
    FUN_0042ddb8(local_8,&local_24);
    uVar4 = FUN_00424640(local_14,local_24);
    FUN_00424860(local_c,local_10,uVar4);
    break;
  case 4:
    FUN_0042dc9c(local_8);
    FUN_00425150(local_c,local_10);
    break;
  case 5:
  case 10:
    FUN_0042ec20(local_8,&local_28);
    FUN_00424e34(local_c,local_10,local_28);
    break;
  case 6:
    uVar4 = FUN_0042eb00(local_8,local_14);
    FUN_00424860(local_c,local_10,uVar4);
    break;
  case 7:
    cVar2 = FUN_0042d348(local_8);
    if (cVar2 == '\r') {
      FUN_0042edc0(local_8);
      FUN_00424860(local_c,local_10,0);
    }
    else if (cVar2 == '\x0e') {
      FUN_0042edc0(local_8);
      uVar4 = FUN_004247ec(local_c,local_10);
      FUN_0042d460(local_8,uVar4);
    }
    else {
      uVar6 = (undefined2)((int)register0x00000010 + -4);
      FUN_0042ddb8(local_8,&local_30);
      FUN_0042e300(local_c,local_10,local_30,uVar6);
    }
    break;
  case 8:
    cVar2 = FUN_0042d348(local_8);
    if (cVar2 == '\r') {
      FUN_0042edc0(local_8);
      FUN_00425430(local_c,local_10,&DAT_00776304);
    }
    else {
      FUN_0042ddb8(local_8,&local_34);
      local_1c = (**(code **)(*local_8 + 0x18))(local_8,local_8[6],local_34);
      local_18 = local_8[6];
      if (local_1c != 0) {
        FUN_00425430(local_c,local_10,&local_1c);
      }
    }
    break;
  case 0xb:
    FUN_0042ecdc(local_8,&local_2c);
    FUN_00424f48(local_c,local_10,local_2c);
    break;
  case 0xc:
    FUN_0042e340();
    break;
  case 0xf:
    FUN_0042e39c();
    break;
  case 0x10:
    FUN_0042df24(local_8);
    FUN_00425490(local_c,local_10);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0042e76c;
  puStack_40 = (undefined1 *)0x42e74f;
  FUN_00405300(&local_34,2,puVar1);
  puStack_40 = (undefined1 *)0x42e757;
  FUN_004059e8(&local_2c);
  puStack_40 = (undefined1 *)0x42e764;
  FUN_00405300(&local_28,3);
  return;
}

