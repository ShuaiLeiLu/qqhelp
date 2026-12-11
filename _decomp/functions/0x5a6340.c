// rea decompile_all
// name: FUN_005a6340
// address: 0x5a6340
// body: available
// range: 0x5a6340-0x5a648c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a635e (push 0x5a648d followed by fs-segment stack chaining); handler 0x5a648d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a6340(int param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_005a648d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_2;
  iVar2 = FUN_00598a40(param_2,param_3,param_5);
  if (iVar2 != 0) {
    iVar3 = FUN_0059861c(param_4,0);
    FUN_005a5ba4(param_1,iVar2,iVar3);
    if (*(int *)(param_1 + 0x20) == 0) {
      *(undefined4 *)(param_1 + 0x14) = 0;
      if (param_4 < 0) {
        FUN_0059998c(local_8,iVar2,param_5,&local_c);
        FUN_00406b9c(param_1 + 4,local_c,PTR_DAT_005952f4);
        *(int *)(param_1 + 0x20) = iVar2;
      }
      else {
        *(int *)(param_1 + 0x20) = param_4 + iVar2;
        FUN_00406a34(param_1 + 4,PTR_DAT_005952f4,1,param_4 + iVar2);
        FUN_00597850(local_8,param_5,param_1 + 4,iVar2,param_4);
      }
    }
    else if (param_4 < 0) {
      FUN_005a6054(param_1,0);
      iVar3 = FUN_005a6210(param_1);
      if ((iVar3 - *(int *)(param_1 + 0x20)) - *(int *)(param_1 + 0x14) < iVar2) {
        FUN_00406a34(param_1 + 4,PTR_DAT_005952f4,1,
                     *(int *)(param_1 + 0x20) + iVar2 + *(int *)(param_1 + 0x10));
      }
      FUN_00597850(local_8,param_5,param_1 + 4,iVar2,
                   *(int *)(param_1 + 0x14) + *(int *)(param_1 + 0x20));
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar2;
    }
    else {
      FUN_00597850(local_8,param_5,param_1 + 4,iVar2,iVar3);
      if (*(int *)(param_1 + 0x20) <= iVar3) {
        *(int *)(param_1 + 0x20) = iVar2 + iVar3;
      }
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_005a6494;
  puStack_20 = (undefined1 *)0x5a648c;
  FUN_00406b60(&local_c,PTR_DAT_005952f4,puVar1);
  return;
}

