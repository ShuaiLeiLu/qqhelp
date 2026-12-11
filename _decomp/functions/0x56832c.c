// rea decompile_all
// name: FUN_0056832c
// address: 0x56832c
// body: available
// range: 0x56832c-0x568538 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x568347 (push 0x568539 followed by fs-segment stack chaining); handler 0x568539 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056832c(int param_1)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined **ppuVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined3 uStack_c;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  uStack_c = 0;
  local_9 = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_00568539;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x3c) != '\0') {
    *PTR_PTR_00787760 = 1;
    DAT_0078cde8 = 0;
    FUN_0055b2f4(*(undefined4 *)(param_1 + 0x38),&local_14);
    uVar5 = *(undefined4 *)(param_1 + 0x34);
    puVar4 = &DAT_00568550;
    ppuVar3 = &PTR_DAT_0056855c;
    uVar6 = local_14;
    FUN_0040565c(&local_10,4);
    FUN_004b2b18(local_10,&DAT_0078cde8,1,ppuVar3,puVar4,uVar5,uVar6);
    if (*(int *)(DAT_0078cde8 + 0xc) == 0) {
      *PTR_PTR_00787760 = 1;
      FUN_0040565c(&local_18,3);
      FUN_004536c8(local_18);
      *PTR_PTR_00787760 = 0;
      puVar1 = puStack_2c;
    }
    else {
      (**(code **)(**(int **)(DAT_0078cde8 + 0xc) + 0x14))(*(int **)(DAT_0078cde8 + 0xc),0,0);
      local_8 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
      FUN_0042bab0(local_8,1);
      (**(code **)(*local_8 + 0x6c))(local_8,*(undefined4 *)(DAT_0078cde8 + 0xc));
      piVar2 = (int *)FUN_0047dac0(PTR_LAB_0047cc00,1,0);
      FUN_0047e018(piVar2,1);
      FUN_0047e07c(piVar2,local_8);
      FUN_00414340(&local_8);
      FUN_0055eb08(param_1,&local_1c);
      FUN_004055e8(*(int *)(param_1 + 0x7888) + 8,local_1c,&DAT_005685cc);
      local_9 = *PTR_DAT_0078765c;
      *PTR_DAT_0078765c = 0x2e;
      (**(code **)(*piVar2 + 0x24))(piVar2,s_GLOBALINFO_005685e8,s_VERSION_005685d8,0,0);
      *(double *)(*(int *)(param_1 + 0x7888) + 0x10) = (double)in_ST0;
      *PTR_DAT_0078765c = local_9;
      FUN_00568a1c(param_1);
      if (DAT_0078cd44 != (int *)0x0) {
        FUN_00414340(&DAT_0078cd44);
      }
      DAT_0078cd44 = piVar2;
      FUN_00560714(param_1);
      FUN_005624d8(param_1);
      FUN_005639c4(param_1);
      FUN_0055f120(param_1);
      if (*(short *)(param_1 + 0xb2) != 0) {
        (**(code **)(param_1 + 0xb0))(*(undefined4 *)(param_1 + 0xb4),param_1);
      }
      *PTR_PTR_00787760 = 0;
      if (DAT_0078cd44 != (int *)0x0) {
        FUN_00414340(&DAT_0078cd44);
      }
      puVar1 = puStack_2c;
      if (DAT_0078cde8 != 0) {
        FUN_00414340(&DAT_0078cde8);
        puVar1 = puStack_2c;
      }
    }
  }
  puStack_2c = puVar1;
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00568540;
  puStack_30 = (undefined1 *)0x568538;
  FUN_00405300(&local_1c,4,puVar1);
  return;
}

