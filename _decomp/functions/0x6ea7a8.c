// rea decompile_all
// name: FUN_006ea7a8
// address: 0x6ea7a8
// body: available
// range: 0x6ea7a8-0x6ea8ef inclusive
// range: 0x6ea8fa-0x6ea92e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea7e3 (push 0x6ea92f followed by fs-segment stack chaining); handler 0x6ea92f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ea810 (push 0x6ea8f0 followed by fs-segment stack chaining); handler 0x6ea8f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ea7a8(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 5;
  do {
    local_c = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  LOCK();
  UNLOCK();
  local_24 = (undefined1 *)0x6ea7d0;
  local_10 = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  local_24 = (undefined1 *)0x6ea7d8;
  FUN_0040578c(0);
  local_28 = &LAB_006ea92f;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_30 = DAT_0078db9c;
  local_34 = &DAT_006ea948;
  puStack_3c = (undefined1 *)0x6ea805;
  uStack_38 = 0;
  local_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040565c(&local_c,3);
  puStack_40 = &LAB_006ea8f0;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  uVar5 = 0;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0061ceac(DAT_0078da84,local_10,&local_2c,&DAT_006ea958,local_10);
  uVar2 = local_2c;
  FUN_0040565c(&local_24,3);
  do {
    cVar3 = FUN_006ea49c();
    if (cVar3 != '\0') {
      *in_FS_OFFSET = uVar2;
      goto LAB_006ea8fa;
    }
    uVar5 = uVar5 + 1;
    if ((uVar5 & 1) == 0) {
      FUN_00403ae8();
      FUN_0040f778(&local_34);
      FUN_0040565c(&local_28,5);
    }
    else {
      FUN_00403ae8();
      FUN_0040f778(&local_30);
      FUN_0040565c(&local_28,5);
    }
    FUN_006ea534(local_28);
  } while ((int)uVar5 < 4);
  FUN_006e7944(PTR_DAT_006cc700);
  *in_FS_OFFSET = uVar2;
LAB_006ea8fa:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_006ea936;
  puStack_40 = (undefined1 *)0x6ea914;
  FUN_00405300(&local_34,5,puVar1);
  puStack_40 = (undefined1 *)0x6ea921;
  FUN_00405300((int)register0x00000010 + -0x1c,2);
  puStack_40 = (undefined1 *)0x6ea92e;
  FUN_00405300(&local_10,2);
  return;
}

