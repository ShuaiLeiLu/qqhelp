// rea decompile_all
// name: FUN_0047ff9c
// address: 0x47ff9c
// body: available
// range: 0x47ff9c-0x480081 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47ffdc (push 0x480082 followed by fs-segment stack chaining); handler 0x480082 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ff9c(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34 [4];
  undefined4 local_24 [4];
  int local_14;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_44 = (undefined1 *)0x47ffbe;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405e68(local_24,PTR_DAT_00401144,4);
  puStack_44 = (undefined1 *)0x47ffd1;
  FUN_00405e68(local_34,PTR_DAT_00401144,4);
  puStack_48 = &LAB_00480082;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  local_d = 0;
  puStack_44 = (undefined1 *)(local_24 + 8);
  FUN_0047fed4(local_8,local_34);
  FUN_0047fed4(local_c,local_24);
  local_14 = 4;
  puVar5 = local_34;
  puVar6 = local_24;
  while( true ) {
    iVar1 = FUN_0040d250(*puVar5,0xffffffff);
    iVar2 = FUN_0040d250(*puVar6,0xffffffff);
    if ((iVar1 == -1) || (iVar2 == -1)) {
      uVar3 = FUN_0040579c(local_c);
      uVar4 = FUN_0040579c(local_8);
      local_d = FUN_0040dea8(uVar4,uVar3);
      goto LAB_00480061;
    }
    if (iVar2 != iVar1) break;
    puVar6 = puVar6 + 1;
    puVar5 = puVar5 + 1;
    local_14 = local_14 + -1;
    if (local_14 == 0) {
LAB_00480061:
      *in_FS_OFFSET = uStack_4c;
      puStack_44 = &LAB_00480089;
      puStack_48 = (undefined1 *)0x480081;
      FUN_00405f54(local_34,PTR_DAT_00401144,8);
      return;
    }
  }
  if (iVar2 < iVar1) {
    local_d = 1;
  }
  else {
    local_d = 0xff;
  }
  goto LAB_00480061;
}

