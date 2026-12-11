// rea decompile_all
// name: FUN_0064c554
// address: 0x64c554
// body: available
// range: 0x64c554-0x64c72a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64c571 (push 0x64c72b followed by fs-segment stack chaining); handler 0x64c72b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064c554(void)

{
  int *piVar1;
  short sVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int *piVar5;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  piVar4 = (int *)(in_stack_00000004 + -4);
  puStack_28 = &LAB_0064c72b;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  FUN_00647508(PTR_LAB_007873b0,&local_8);
  FUN_00407344(*piVar4 + 0x178,local_8,&DAT_0064c738);
  (**(code **)(**(int **)(*piVar4 + 0x178) + 0xf0))();
  FUN_00407410();
  (**(code **)(**(int **)(*piVar4 + 0x178) + 0x44))();
  FUN_00407410();
  piVar1 = *(int **)(*piVar4 + 0x178);
  (**(code **)(*piVar1 + 100))();
  FUN_00407410();
  if (*(int *)(*piVar4 + 0x1d0) != 0) {
    FUN_00405b74(&local_c,*(undefined4 *)(*piVar4 + 0x1d0));
    (**(code **)(**(int **)(*piVar4 + 0x178) + 0x148))();
    FUN_00407410();
    FUN_00652614(*piVar4);
  }
  FUN_00651088(*piVar4);
  if (*(short *)(*piVar4 + 0x24a) != 0) {
    sVar2 = FUN_00421980(in_stack_00000004 + -0x18);
    if (sVar2 == 9) {
      FUN_0041f89c(&local_10,in_stack_00000004 + -0x18);
      piVar5 = *(int **)(*piVar4 + 0x178);
      uVar3 = local_10;
      (**(code **)(*piVar5 + 0x28))();
      FUN_00407410();
    }
    else {
      uVar3 = FUN_00407300(&local_14);
      piVar5 = *(int **)(*(int *)(*piVar4 + 0x1a0) + 0x30);
      (**(code **)(*piVar5 + 0x20))();
      FUN_00407410();
      if (local_14 != 0) {
        FUN_00407300(&local_18);
        (**(code **)(**(int **)(*(int *)(*piVar4 + 0x1a0) + 0x30) + 0x20))();
        FUN_00407410();
        (**(code **)(**(int **)(*piVar4 + 0x178) + 0x28))();
        FUN_00407410();
      }
    }
    (**(code **)(*piVar4 + 0x248))
              (*(undefined4 *)(*piVar4 + 0x24c),*piVar4,*(undefined4 *)(*piVar4 + 0x178),piVar5,
               uVar3);
  }
  *in_FS_OFFSET = piVar1;
  FUN_00405f54(&local_18,PTR_LAB_0064307c,2,&LAB_0064c732);
  FUN_00407300(&local_10);
  FUN_004059e8(&local_c);
  FUN_00407300(&local_8);
  return;
}

