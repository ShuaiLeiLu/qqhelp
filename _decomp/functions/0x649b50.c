// rea decompile_all
// name: FUN_00649b50
// address: 0x649b50
// body: available
// range: 0x649b50-0x649d4f inclusive
// range: 0x649d5a-0x649da7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x649b6e (push 0x649da8 followed by fs-segment stack chaining); handler 0x649da8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x649b92 (push 0x649d50 followed by fs-segment stack chaining); handler 0x649d50 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00649b50(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_EBX;
  int unaff_ESI;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  int in_stack_00000004;
  int *local_3c;
  undefined4 local_38;
  int local_34;
  int *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_20 = (int)register0x00000010 + -4;
  local_10 = (int *)&DAT_00000007;
  do {
    local_8 = (int *)0x0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_24 = &LAB_00649da8;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = (undefined1 *)0x649b7c;
  iVar2 = FUN_0064a5ec(*(undefined4 *)(in_stack_00000004 + -4));
  local_2c = (undefined1 *)0x649b87;
  FUN_00407318(&local_c,*(undefined4 *)(iVar2 + 0x30));
  local_30 = (int *)&LAB_00649d50;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_38 = 0x649b9d;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_38 = FUN_00407300((int)register0x00000010 + -0x14);
  local_3c = local_c;
  (**(code **)(*local_c + 0x4c))();
  FUN_00407410();
  (**(code **)(*unaff_EBX + 0x24))();
  FUN_00407410();
  FUN_00407300((int)register0x00000010 + -0x1c);
  (**(code **)(*local_c + 0x4c))();
  FUN_00407410();
  (**(code **)(*unaff_EDI + 0x1c))();
  FUN_00407410();
  if (-1 < unaff_ESI + -1) {
    iVar2 = 0;
    do {
      uVar3 = FUN_00407300(&local_10);
      FUN_0041f9a4(&local_2c,iVar2,0xfc,uVar3);
      FUN_00407300(&local_30);
      (**(code **)(*local_c + 0x4c))();
      FUN_00407410();
      (**(code **)(*local_30 + 0x30))();
      FUN_00407410();
      FUN_00407300(&local_8);
      (**(code **)(*local_10 + 0x54))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x3c))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x30))();
      FUN_00407410();
      FUN_004059e8(&local_3c);
      (**(code **)(*local_10 + 0x20))();
      FUN_00407410();
      (**(code **)(*local_c + 0x48))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x44))();
      FUN_00407410();
      (**(code **)(*local_8 + 0x40))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x4c))();
      FUN_00407410();
      (**(code **)(*local_8 + 0x48))();
      FUN_00407410();
      (**(code **)(*local_10 + 0x5c))();
      FUN_00407410();
      (**(code **)(*local_8 + 0x60))();
      FUN_00407410();
      iVar4 = FUN_00649e3c(*(undefined4 *)(in_stack_00000004 + -4));
      FUN_00407318(iVar4 + 0xc,local_8);
      iVar2 = iVar2 + 1;
      unaff_ESI = unaff_ESI + -1;
    } while (unaff_ESI != 0);
  }
  piVar1 = local_3c;
  *in_FS_OFFSET = (int)unaff_EDI;
  *in_FS_OFFSET = (int)register0x00000010 + -0x18;
  local_3c = (int *)&LAB_00649daf;
  FUN_004059e8(&local_3c,(int)register0x00000010 + -0x18,piVar1);
  FUN_00407300(&local_30);
  FUN_0041b448(&local_2c);
  FUN_00407300((int)register0x00000010 + -0x1c);
  FUN_00407300((int)register0x00000010 + -0x14);
  FUN_00407300(&local_10);
  FUN_00407300(&local_c);
  FUN_00407300(&local_8);
  return;
}

