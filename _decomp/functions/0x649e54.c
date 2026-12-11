// rea decompile_all
// name: FUN_00649e54
// address: 0x649e54
// body: available
// range: 0x649e54-0x649f2c inclusive
// range: 0x649f37-0x649fc8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x649e74 (push 0x649fc9 followed by fs-segment stack chaining); handler 0x649fc9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x649e8f (push 0x649f2d followed by fs-segment stack chaining); handler 0x649f2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00649e54(int param_1)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_EBX;
  int iVar5;
  int unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int *local_34;
  undefined1 *local_30;
  int *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 local_c [2];
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  local_1c = (int *)(auStack_a + 6);
  iVar4 = 6;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &LAB_00649fc9;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  piVar2 = (int *)(auStack_a + 6);
  local_8 = param_1;
  if (*(char *)(param_1 + 0x1c) != '\0') {
    local_2c = &DAT_00649f2d;
    local_30 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = &local_30;
    local_34 = (int *)0x1;
    local_28 = auStack_a + 6;
    FUN_0064970c(param_1,&DAT_00649fdc,3,local_c,0);
    FUN_0064a620(local_8,local_c + -4);
    (**(code **)(*unaff_EBX + 0x28))();
    FUN_00407410();
    FUN_0064a620(local_8,local_c + -0xc);
    (**(code **)(*unaff_EDI + 0x1c))();
    local_34 = (int *)0x649ee3;
    FUN_00407410();
    iVar4 = unaff_ESI + -1;
    if (-1 < iVar4) {
      do {
        local_34 = (int *)0x649ef8;
        FUN_0041f9a4(&local_28,iVar4,0xfc);
        local_34 = local_1c;
        FUN_0064a620(local_8,&local_2c);
        (**(code **)(*local_2c + 0x2c))();
        local_34 = (int *)0x649f1d;
        FUN_00407410();
        iVar4 = iVar4 + -1;
      } while (iVar4 != -1);
    }
    puVar1 = local_28;
    *in_FS_OFFSET = local_30;
    local_28 = (undefined1 *)0x649f3f;
    iVar4 = FUN_00429bc8(local_8,local_30,puVar1);
    if (-1 < iVar4 + -1) {
      iVar5 = 0;
      do {
        local_28 = (undefined1 *)0x649f53;
        uVar3 = FUN_0064a60c(local_8,iVar5);
        local_28 = (undefined1 *)0x649f5b;
        FUN_0064b0f8(uVar3,&local_30);
        local_28 = local_30;
        local_2c = (int *)0x649f6a;
        FUN_0064a620(local_8,&local_34);
        local_2c = local_34;
        local_30 = (undefined1 *)0x649f73;
        (**(code **)(*local_34 + 0x28))();
        local_28 = (undefined1 *)0x649f78;
        FUN_00407410();
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(undefined1 *)(local_8 + 0x1c) = 0;
    piVar2 = local_1c;
  }
  local_1c = piVar2;
  piVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = (int *)&LAB_00649fd0;
  local_20 = (undefined1 *)0x649f98;
  FUN_00407300(&local_34,local_24,piVar2);
  local_20 = (undefined1 *)0x649fa0;
  FUN_00407300(&local_30);
  local_20 = (undefined1 *)0x649fa8;
  FUN_00407300(&local_2c);
  local_20 = (undefined1 *)0x649fb0;
  FUN_0041b448(&local_28);
  local_20 = (undefined1 *)0x649fb8;
  FUN_00407300(local_c + -0xc);
  local_20 = (undefined1 *)0x649fc0;
  FUN_00407300(local_c + -4);
  local_20 = (undefined1 *)0x649fc8;
  FUN_00407300(local_c);
  return;
}

