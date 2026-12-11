// rea decompile_all
// name: FUN_005ae0b8
// address: 0x5ae0b8
// body: available
// range: 0x5ae0b8-0x5ae1fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ae0db (push 0x5ae1fc followed by fs-segment stack chaining); handler 0x5ae1fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ae0b8(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4,
                 undefined1 *param_5,undefined2 *param_6,undefined4 param_7)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_005ae1fc;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_3;
  if ((byte)(*(char *)(param_1 + 0xa1) - 1U) < 2) {
    FUN_004077e0(PTR_PTR_00787680,&local_10);
    FUN_00594e4c(PTR_PTR_005abcc0,1,local_10);
    FUN_00404c50();
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  cVar2 = FUN_005a501c(param_2,param_4);
  if (cVar2 == '\0') {
    FUN_004052dc(param_7);
    *param_6 = 0;
    *param_5 = 0;
  }
  else {
    iVar3 = FUN_00406858(*local_8);
    FUN_00406a34(&local_c,PTR_DAT_005952f4,1,iVar3 + 200);
    uVar4 = FUN_005a4c34(param_2,&local_c,param_7,param_5,param_6);
    FUN_00406a34(&local_c,PTR_DAT_005952f4,1,uVar4);
    FUN_005add6c(param_1,local_c,param_7,&local_14,param_5,param_6);
    FUN_00406b9c(&local_c,local_14,PTR_DAT_005952f4);
    uVar4 = FUN_00406858(local_c);
    FUN_00597850(local_c,0,local_8,uVar4,0);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005ae203;
  puStack_28 = (undefined1 *)0x5ae1e5;
  FUN_00406b60(&local_14,PTR_DAT_005952f4,puVar1);
  puStack_28 = (undefined1 *)0x5ae1ed;
  FUN_004052dc(&local_10);
  puStack_28 = (undefined1 *)0x5ae1fb;
  FUN_00406b60(&local_c,PTR_DAT_005952f4);
  return;
}

