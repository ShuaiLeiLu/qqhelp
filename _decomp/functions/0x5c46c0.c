// rea decompile_all
// name: FUN_005c46c0
// address: 0x5c46c0
// body: available
// range: 0x5c46c0-0x5c476c inclusive
// range: 0x5c4774-0x5c478e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c46e2 (push 0x5c478f followed by fs-segment stack chaining); handler 0x5c478f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c4702 (push 0x5c476d followed by fs-segment stack chaining); handler 0x5c476d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c46c0(int *param_1,undefined4 param_2,int *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_24 = &LAB_005c478f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_3;
  if (param_3 == (int *)0x0) {
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_005c4796;
    puStack_24 = (undefined1 *)0x5c478e;
    FUN_00405300(&local_14,2,(int)register0x00000010 + -4);
    return;
  }
  puStack_2c = (undefined1 *)0x5c46f7;
  FUN_0042a12c(param_3);
  puStack_30 = &LAB_005c476d;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_c = 0;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    iVar3 = (**(code **)(*param_1 + 0x14))();
    puVar1 = puStack_2c;
    if (iVar3 <= local_c) break;
    FUN_005c4994(param_1,local_c,&local_10);
    cVar2 = FUN_0059a348(param_2,local_10);
    if (cVar2 == '\0') {
      FUN_005c4ba4(param_1,&local_c);
    }
    else {
      FUN_005c4a44(param_1,&local_c,&local_14);
      (**(code **)(*local_8 + 0x38))(local_8,local_14);
    }
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x5c4774;
  puStack_30 = (undefined1 *)0x5c476c;
  FUN_0042a1e8(local_8,uStack_34,puVar1);
  return;
}

