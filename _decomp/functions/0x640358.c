// rea decompile_all
// name: FUN_00640358
// address: 0x640358
// body: available
// range: 0x640358-0x640443 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64038b (push 0x640444 followed by fs-segment stack chaining); handler 0x640444 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640358(undefined4 param_1,int *param_2,int param_3,char param_4)

{
  undefined1 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 local_2011 [4057];
  undefined4 uStack_1038;
  undefined4 uStack_1034;
  undefined1 *puStack_1030;
  undefined4 uStack_102c;
  undefined1 *puStack_1028;
  undefined1 *puStack_1024;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1024 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)0x2;
  do {
    piVar3 = piVar2;
    piVar2 = (int *)((int)piVar3 + -1);
  } while ((int *)((int)piVar3 + -1) != (int *)0x0);
  local_c = 0;
  puStack_1028 = &LAB_00640444;
  uStack_102c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_102c;
  local_8 = param_3;
  if (param_4 == '\0') {
    puStack_1030 = (undefined1 *)0x6403af;
    iVar4 = (**(code **)(*param_2 + 0x70))();
    if (iVar4 < 0x2001) {
      if (local_8 != 0) {
        puStack_1030 = local_2011;
        uStack_1034 = 1;
        uStack_1038 = 0x64041c;
        (**(code **)(*piVar3 + 0xa8))(piVar3,param_2,local_8);
      }
      puStack_1030 = (undefined1 *)0x64042e;
      (**(code **)(*piVar3 + 0x1e8))(piVar3,param_2,local_2011);
    }
    else {
      puStack_1030 = (undefined1 *)0x6403bd;
      uVar5 = (**(code **)(*param_2 + 0x70))();
      puStack_1030 = (undefined1 *)0x6403c7;
      FUN_00405928(&local_c,uVar5);
      puStack_1030 = (undefined1 *)0x6403cf;
      uVar5 = FUN_0040579c(local_c);
      if (local_8 != 0) {
        uStack_1034 = 1;
        uStack_1038 = 0x6403ed;
        puStack_1030 = (undefined1 *)uVar5;
        (**(code **)(*piVar3 + 0xa8))(piVar3,param_2,local_8);
      }
      puStack_1030 = (undefined1 *)0x6403fc;
      (**(code **)(*piVar3 + 0x1e8))(piVar3,param_2,uVar5);
    }
  }
  else {
    puStack_1030 = (undefined1 *)0x6403a3;
    puStack_1024 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*piVar3 + 0x1e8))(piVar3,param_2,param_3);
  }
  puVar1 = puStack_1024;
  *in_FS_OFFSET = uStack_102c;
  puStack_1024 = &LAB_0064044b;
  puStack_1028 = (undefined1 *)0x640443;
  FUN_004052dc(&local_c,uStack_102c,puVar1);
  return;
}

