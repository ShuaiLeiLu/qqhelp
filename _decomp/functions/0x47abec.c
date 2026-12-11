// rea decompile_all
// name: FUN_0047abec
// address: 0x47abec
// body: available
// range: 0x47abec-0x47aca6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47ac11 (push 0x47aca7 followed by fs-segment stack chaining); handler 0x47aca7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047abec(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined4 local_10c;
  undefined1 local_108 [256];
  undefined4 local_8;
  
  puStack_118 = local_108 + 0x104;
  local_10c = 0;
  local_8 = 0;
  puStack_11c = &LAB_0047aca7;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  FUN_00405374(&local_8,*(undefined4 *)(param_2 + 4));
  uVar4 = 0;
  uVar5 = local_8 == 0;
  if (!(bool)uVar5) {
    uVar2 = FUN_0040da40(local_8);
    FUN_00403d74(local_108,uVar2);
    FUN_004039b8(local_108,&DAT_0047acb4);
    if (!(bool)uVar4 && !(bool)uVar5) {
      FUN_004055a4(&local_8,&LAB_0047acc0);
    }
  }
  FUN_0047a3f8(param_1,&local_10c);
  uVar2 = FUN_0040579c(local_10c);
  uVar3 = FUN_0040579c(local_8);
  FUN_0047aa84(param_1,uVar3,uVar2);
  puVar1 = puStack_11c;
  *in_FS_OFFSET = 0x10;
  puStack_11c = &LAB_0047acae;
  uStack_120 = 0x47ac9e;
  FUN_004052dc(&local_10c,0x10,puVar1);
  uStack_120 = 0x47aca6;
  FUN_004052dc(&local_8);
  return;
}

