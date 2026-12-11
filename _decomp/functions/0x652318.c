// rea decompile_all
// name: FUN_00652318
// address: 0x652318
// body: available
// range: 0x652318-0x652477 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x652335 (push 0x652478 followed by fs-segment stack chaining); handler 0x652478 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00652318(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  bool bVar5;
  int *in_stack_ffffffc4;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_2c = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_30 = &LAB_00652478;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  cVar2 = FUN_0063f670(param_1);
  if ((cVar2 != '\0') && (*(int *)(param_1 + 0x1d0) == 0)) {
    cVar2 = FUN_006519e8(param_1,CONCAT22(extraout_var,DAT_00652488));
    if (cVar2 != '\0') {
      FUN_004059e8(&local_8);
      (**(code **)(**(int **)(param_1 + 0x178) + 0x14c))();
      FUN_00407410();
      bVar5 = true;
      FUN_00405cb0(local_8);
      if (!bVar5) {
        FUN_0063cee8(*(undefined4 *)(param_1 + 0x1c8));
        FUN_004059e8(&local_14);
        in_stack_ffffffc4 = *(int **)(param_1 + 0x178);
        (**(code **)(*in_stack_ffffffc4 + 0x14c))();
        FUN_00407410();
        FUN_00405564(&local_10,local_14);
        uVar3 = FUN_0063ce58(*(undefined4 *)(param_1 + 0x1c8),local_10);
        FUN_0063cb3c(uVar3,&local_c);
        FUN_00405330(param_1 + 0x1b4,local_c);
        goto LAB_0065242b;
      }
    }
    uVar4 = (uint)DAT_0065248c;
    in_stack_ffffffc4 = &local_18;
    FUN_00652248(param_1,&local_20);
    FUN_00405564(&local_1c,local_20);
    FUN_00413aa4(local_1c,&LAB_006524a4,&DAT_00652498,in_stack_ffffffc4,uVar4);
    FUN_00405330(param_1 + 0x1b4,local_18);
  }
LAB_0065242b:
  FUN_00405330(param_2,*(undefined4 *)(param_1 + 0x1b4));
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)in_stack_ffffffc4;
  puStack_34 = &LAB_0065247f;
  FUN_004059e8(&local_20,in_stack_ffffffc4,puVar1);
  FUN_00405300(&local_1c,2);
  FUN_004059e8(&local_14);
  FUN_00405300(&local_10,2);
  FUN_004059e8(&local_8);
  return;
}

