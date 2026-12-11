// rea decompile_all
// name: FUN_005599f8
// address: 0x5599f8
// body: available
// range: 0x5599f8-0x559ae4 inclusive
// range: 0x559aec-0x559b37 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x559a2a (push 0x559b38 followed by fs-segment stack chaining); handler 0x559b38 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x559abc (push 0x559ae5 followed by fs-segment stack chaining); handler 0x559ae5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005599f8(int param_1,char param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 auStack_28 [16];
  
  if (param_2 != '\0') {
    puStack_2c = (undefined1 *)0x559a0b;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
  }
  uVar3 = param_5;
  puStack_2c = (undefined1 *)0x559a1f;
  FUN_00407374(param_4);
  puStack_30 = &LAB_00559b38;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x559a37;
  puStack_2c = auStack_28 + 0x24;
  FUN_0040437c(param_1,0);
  *(undefined4 *)(param_1 + 0x20) = 0;
  puStack_38 = (undefined1 *)0x559a4b;
  uVar2 = FUN_0040437c(PTR_PTR_00426744,1);
  *(undefined4 *)(param_1 + 0x28) = uVar2;
  puStack_38 = (undefined1 *)0x559a5f;
  FUN_00407318(param_1 + 0x10,param_4);
  puStack_38 = (undefined1 *)0x559a6a;
  FUN_00407300(param_1 + 0x14);
  puStack_38 = (undefined1 *)0x559a75;
  FUN_00407300(param_1 + 0x18);
  *(int *)(param_1 + 0xc) = param_3;
  puStack_38 = (undefined1 *)0x559a85;
  uVar2 = FUN_0055986c(uVar3);
  *(undefined4 *)(param_1 + 4) = uVar2;
  if (*(int *)(param_1 + 0xc) == 0) {
    puStack_38 = (undefined1 *)0x559aae;
    uVar2 = FUN_005599dc();
    puStack_3c = &LAB_00559ae5;
    uStack_40 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_40;
    puStack_38 = auStack_28 + 0x24;
    uVar3 = FUN_005598a0(uVar2,uVar3);
    puVar1 = puStack_38;
    *(undefined4 *)(param_1 + 8) = uVar3;
    *in_FS_OFFSET = uStack_40;
    puStack_38 = (undefined1 *)0x559aec;
    puStack_3c = (undefined1 *)0x559ae4;
    FUN_00559900(uVar2,uStack_40,puVar1);
    return;
  }
  puStack_38 = (undefined1 *)0x559aa1;
  uVar3 = FUN_005598a0(*(undefined4 *)(param_3 + 8),uVar3);
  puVar1 = puStack_2c;
  *(undefined4 *)(param_1 + 8) = uVar3;
  if (*(int *)(param_1 + 0xc) == 0) {
    *(undefined4 *)(param_1 + 0xc) = DAT_0077af6c;
  }
  while (param_3 != 0) {
    param_3 = *(int *)(param_3 + 0xc);
    if (param_3 != 0) {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 1;
    }
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00559b3f;
  puStack_30 = (undefined1 *)0x559b37;
  FUN_00407300(&param_4,uStack_34,puVar1);
  return;
}

