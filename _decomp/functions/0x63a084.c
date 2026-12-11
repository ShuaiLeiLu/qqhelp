// rea decompile_all
// name: FUN_0063a084
// address: 0x63a084
// body: available
// range: 0x63a084-0x63a170 inclusive
// range: 0x63a194-0x63a1b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63a0aa (push 0x63a1b7 followed by fs-segment stack chaining); handler 0x63a1b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63a0b8 (push 0x63a171 followed by fs-segment stack chaining); handler 0x63a171 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063a084(int param_1,undefined4 param_2,char param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_c = 0;
  puStack_30 = &LAB_0063a1b7;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  puStack_3c = &LAB_0063a171;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_2;
  cVar2 = FUN_00636624(param_1,&local_14,0);
  if (cVar2 == '\0') {
    FUN_004052dc(local_8);
  }
  else {
    if ((param_3 == '\0') && (*(int *)(param_1 + 0xe4) != 0)) {
      FUN_00405374(&local_c,*(undefined4 *)(param_1 + 0xe4));
    }
    else {
      FUN_00405374(&local_c,*(undefined4 *)(param_1 + 0xe0));
    }
    if (local_c == 0) {
      if (*(char *)(param_1 + 0xe8) == '\0') {
        uVar3 = 0;
        uVar4 = 0;
      }
      else {
        if (param_3 == '\0') {
          uVar3 = 2;
        }
        else {
          uVar3 = 4;
        }
        uVar4 = *PTR_DAT_00786ad0;
      }
      FUN_0040f810(uVar3,uVar4,&local_18,local_14,local_10);
      FUN_00405330(local_8,local_18);
    }
    else {
      FUN_0040f8a0(local_c,&local_1c);
      FUN_00405330(local_8,local_1c);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_0063a1be;
  puStack_30 = (undefined1 *)0x63a1ae;
  FUN_00405300(&local_1c,2,puVar1);
  puStack_30 = (undefined1 *)0x63a1b6;
  FUN_004052dc(&local_c);
  return;
}

