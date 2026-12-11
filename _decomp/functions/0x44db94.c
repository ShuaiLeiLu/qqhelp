// rea decompile_all
// name: FUN_0044db94
// address: 0x44db94
// body: available
// range: 0x44db94-0x44dcc6 inclusive
// range: 0x44dcce-0x44dce8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44dbb8 (push 0x44dce9 followed by fs-segment stack chaining); handler 0x44dce9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44dbe4 (push 0x44dcc7 followed by fs-segment stack chaining); handler 0x44dcc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044db94(int *param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_0044dce9;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_c = param_3;
  local_8 = param_1;
  if ((byte)(*(char *)(param_1[4] + 0x238) - 3U) < 2) {
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_0044dcf0;
    puStack_28 = (undefined1 *)0x44dce8;
    FUN_00405300(&local_14,2,(int)register0x00000010 + -4);
    return;
  }
  puStack_30 = (undefined1 *)0x44dbd9;
  FUN_0042a12c(param_1);
  puStack_34 = &LAB_0044dcc7;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0xc))(local_8,param_2,&local_10);
  uVar2 = FUN_004045b4(local_8[4],param_2);
  (**(code **)(*local_8 + 0xc))(local_8,local_c,&local_14);
  (**(code **)(*local_8 + 0x20))(local_8,param_2,local_14);
  uVar3 = FUN_004045b4(local_8[4],local_c);
  FUN_004045b4(local_8[4],param_2,uVar3);
  (**(code **)(*local_8 + 0x20))(local_8,local_c,local_10);
  FUN_004045b4(local_8[4],local_c,uVar2);
  iVar4 = (**(code **)(*(int *)local_8[4] + 0xcc))();
  if (param_2 == iVar4) {
    (**(code **)(*(int *)local_8[4] + 0xd0))((int *)local_8[4],local_c);
  }
  else {
    iVar4 = (**(code **)(*(int *)local_8[4] + 0xcc))();
    if (iVar4 == local_c) {
      (**(code **)(*(int *)local_8[4] + 0xd0))((int *)local_8[4],param_2);
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x44dcce;
  puStack_34 = (undefined1 *)0x44dcc6;
  FUN_0042a1e8(local_8,uStack_38,puVar1);
  return;
}

