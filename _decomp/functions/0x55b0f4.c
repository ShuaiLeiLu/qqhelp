// rea decompile_all
// name: FUN_0055b0f4
// address: 0x55b0f4
// body: available
// range: 0x55b0f4-0x55b26a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55b119 (push 0x55b26b followed by fs-segment stack chaining); handler 0x55b26b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055b0f4(undefined4 *param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *in_FS_OFFSET;
  undefined4 *puStack_3c;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_0055b26b;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  uStack_8 = 0;
  uVar2 = FUN_004045f8(*param_1);
  puStack_3c = (undefined4 *)0x55b12e;
  local_c = FUN_004246a4(uVar2,param_2);
  if (local_c != 0) {
    uVar2 = FUN_004247ec(param_1,local_c);
    puStack_3c = &local_10;
    FUN_0042495c(local_c,uVar2,0);
    if (param_4 == '\0') {
      FUN_004055e8(&local_14,&DAT_0055b288,param_3);
      iVar3 = FUN_004058e0(local_14,local_10);
      if (iVar3 < 1) {
        FUN_004055e8(&local_1c,param_3,&DAT_0055b288);
        iVar3 = FUN_004058e0(local_1c,local_10);
        if (iVar3 < 1) {
          iVar3 = FUN_004058e0(param_3,local_10);
          if (iVar3 < 1) goto LAB_0055b250;
          uVar2 = FUN_0040559c(param_3);
          FUN_0040583c(&local_10,iVar3,uVar2);
        }
        else {
          FUN_004055e8(&local_20,&DAT_0055b288,param_3);
          uVar2 = FUN_0040559c(local_20);
          FUN_0040583c(&local_10,iVar3,uVar2);
        }
      }
      else {
        FUN_004055e8(&local_18,&DAT_0055b288,param_3);
        uVar2 = FUN_0040559c(local_18);
        FUN_0040583c(&local_10,iVar3,uVar2);
      }
      FUN_00424b64(param_1,local_c,local_10);
    }
    else {
      iVar3 = FUN_004058e0(local_10,param_3);
      if (iVar3 < 1) {
        FUN_0040565c(&local_10,3);
        FUN_00424b64(param_1,local_c,local_10);
      }
    }
  }
LAB_0055b250:
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  puStack_34 = &LAB_0055b272;
  iStack_38 = 0x55b26a;
  FUN_00405300(&local_20,5,puVar1);
  return;
}

