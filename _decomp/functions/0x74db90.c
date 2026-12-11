// rea decompile_all
// name: FUN_0074db90
// address: 0x74db90
// body: available
// range: 0x74db90-0x74dc43 inclusive
// range: 0x74dc4b-0x74dc54 inclusive
// range: 0x74dc5f-0x74dc82 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74dbb9 (push 0x74dc83 followed by fs-segment stack chaining); handler 0x74dc83 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74dbcc (push 0x74dc55 followed by fs-segment stack chaining); handler 0x74dc55 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74dbec (push 0x74dc44 followed by fs-segment stack chaining); handler 0x74dc44 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074db90(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  undefined4 local_8;
  
  local_18 = 0;
  puStack_28 = (undefined1 *)0x74dbae;
  FUN_00405e38(&local_14,PTR_DAT_005e580c);
  puStack_2c = &LAB_0074dc83;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_8 = 0;
  puStack_38 = &LAB_0074dc55;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x74dbdd;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_005e5b6c(*(undefined4 *)(param_1 + 0x68c),&local_14);
  puVar1 = puStack_28;
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_3c;
    *in_FS_OFFSET = local_30;
    puStack_28 = &LAB_0074dc8a;
    puStack_2c = (undefined1 *)0x74dc74;
    FUN_004052dc(&local_18,local_30,puVar1);
    puStack_2c = (undefined1 *)0x74dc82;
    FUN_00405f08(&local_14,PTR_DAT_005e580c);
    return;
  }
  puStack_44 = &LAB_0074dc44;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    iVar3 = (**(code **)(*local_10 + 0x80))();
    if (extraout_EDX == 0) {
      if (iVar3 != 0) {
LAB_0074dc08:
        FUN_00405564(&local_18,local_14);
        local_8 = FUN_0040d250(local_18,0);
        break;
      }
    }
    else if (0 < extraout_EDX) goto LAB_0074dc08;
    cVar2 = FUN_005e5c14(&local_14);
  } while (cVar2 != '\0');
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = (undefined1 *)0x74dc4b;
  puStack_44 = (undefined1 *)0x74dc43;
  FUN_005e5c8c(&local_14,uStack_48,puVar1);
  return;
}

