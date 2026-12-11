// rea decompile_all
// name: FUN_004a60b0
// address: 0x4a60b0
// body: available
// range: 0x4a60b0-0x4a61ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a60f3 (push 0x4a61ee followed by fs-segment stack chaining); handler 0x4a61ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a60b0(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_430;
  undefined1 *puStack_42c;
  undefined1 *puStack_428;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410 [256];
  undefined1 local_d;
  undefined4 local_c;
  int local_8;
  
  local_418 = 0;
  local_414 = 0;
  local_c = 0;
  puStack_428 = (undefined1 *)0x4a60e8;
  local_8 = param_1;
  FUN_00405e68(local_410,PTR_DAT_00401144,0x100);
  puStack_42c = &LAB_004a61ee;
  uStack_430 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_430;
  puStack_428 = (undefined1 *)(local_410 + 0x103);
  FUN_004a5f78(local_410,0xff);
  FUN_004052dc(&local_c);
  iVar2 = FUN_0040559c(local_8);
  if (0 < iVar2) {
    iVar3 = 1;
    do {
      FUN_004055a4(&local_c,local_410[*(byte *)(local_8 + -1 + iVar3)]);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_004052dc(param_2);
  iVar2 = FUN_0040559c(local_c);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 7;
  }
  iVar2 = iVar2 >> 3;
  if (0 < iVar2) {
    do {
      FUN_004057fc(local_c,1,8,&local_414);
      FUN_004a5d2c(&local_d,local_414);
      FUN_004054c4(&local_418,local_d);
      FUN_004055a4(param_2,local_418);
      FUN_0040583c(&local_c,1,8);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_428;
  *in_FS_OFFSET = uStack_430;
  puStack_428 = &LAB_004a61f5;
  puStack_42c = (undefined1 *)0x4a61cf;
  FUN_00405300(&local_418,2,puVar1);
  puStack_42c = (undefined1 *)0x4a61e5;
  FUN_00405f54(local_410,PTR_DAT_00401144,0x100);
  puStack_42c = (undefined1 *)0x4a61ed;
  FUN_004052dc(&local_c);
  return;
}

