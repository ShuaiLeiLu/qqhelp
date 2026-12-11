// rea decompile_all
// name: FUN_00634dc0
// address: 0x634dc0
// body: available
// range: 0x634dc0-0x634f5f inclusive
// range: 0x634f77-0x634f94 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x634de8 (push 0x634f95 followed by fs-segment stack chaining); handler 0x634f95 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x634e38 (push 0x634f60 followed by fs-segment stack chaining); handler 0x634f60 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00634dc0(int param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 0;
  puStack_28 = (undefined1 *)0x634ddd;
  local_8 = param_2;
  FUN_0040578c(param_4);
  puStack_2c = &LAB_00634f95;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_34 = 0x634df2;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00634b0c(param_1);
  if (iVar3 == 0) {
    uStack_34 = 0;
    puStack_38 = (undefined1 *)0x634e07;
    FUN_004077e0(PTR_PTR_00787478,&local_10);
    local_18 = *(undefined4 *)(param_1 + 0xc);
    local_14 = 0xb;
    puStack_38 = (undefined1 *)0x634e20;
    FUN_006341e0(local_10,&local_18,0);
  }
  puStack_38 = (undefined1 *)0x634e2a;
  local_c = (int *)(**(code **)(iVar3 + 0x2c))(iVar3,1,local_8);
  puStack_3c = &LAB_00634f60;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  uVar4 = FUN_00634bc4(param_1);
  (**(code **)(*local_c + 0xc4))(local_c,uVar4);
  if (param_4 == 0) {
    FUN_00637268(local_c,*(undefined4 *)(param_1 + 0xc));
  }
  else {
    FUN_00637268(local_c,param_4);
  }
  *(bool *)((int)local_c + 0x45) = (*(byte *)(param_1 + 0x22) & 4) != 0;
  FUN_0063743c(local_c,(*(byte *)(param_1 + 0x22) & 2) != 0);
  (**(code **)(*local_c + 0xdc))(local_c,*(undefined1 *)(param_1 + 0x21));
  cVar2 = FUN_00404544(local_c,PTR_PTR_00631830);
  if (cVar2 == '\0') {
    cVar2 = FUN_00404544(local_c,PTR_PTR_00631a34);
    if (cVar2 != '\0') {
      local_c[0x3d] = *(int *)(param_1 + 0x14);
    }
  }
  else {
    local_c[0x40] = *(int *)(param_1 + 0x14);
  }
  if (param_3 == 0) {
    (**(code **)(*local_c + 0xb8))(local_c,*(undefined4 *)(*(int *)(param_1 + 4) + 0x1c));
  }
  else {
    (**(code **)(*local_c + 0xc0))(local_c,param_3);
  }
  if (((*(byte *)(param_1 + 0x22) & 0x20) != 0) || (*(char *)(param_1 + 0x21) == '\x17')) {
    cVar2 = FUN_00404544(local_c,PTR_PTR_0062fc00);
    if (cVar2 != '\0') {
      *(undefined1 *)(local_c + 0x38) = 1;
    }
  }
  if (*(char *)(param_1 + 0x20) != '\0') {
    (**(code **)(*local_c + 0xbc))(local_c,3);
  }
  if ((*(byte *)(param_1 + 0x22) & 0x10) != 0) {
    cVar2 = FUN_00404544(local_c,PTR_PTR_00632128);
    if (cVar2 != '\0') {
      FUN_0063be44(local_c,1);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00634f9c;
  uStack_30 = 0x634f8c;
  FUN_004052dc(&local_10,uStack_34,puVar1);
  uStack_30 = 0x634f94;
  FUN_004052dc(&param_4);
  return;
}

