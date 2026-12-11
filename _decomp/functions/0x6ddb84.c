// rea decompile_all
// name: FUN_006ddb84
// address: 0x6ddb84
// body: available
// range: 0x6ddb84-0x6ddc14 inclusive
// range: 0x6ddc1f-0x6ddc49 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddb9b (push 0x6ddc4a followed by fs-segment stack chaining); handler 0x6ddc4a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ddba9 (push 0x6ddc15 followed by fs-segment stack chaining); handler 0x6ddc15 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ddb84(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_006ddc4a;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  puStack_34 = &LAB_006ddc15;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  uVar2 = FUN_00589780(uVar2,s_highAnimalsJSON_006ddc60);
  FUN_00589674(uVar2,&local_10);
  FUN_00405564(&local_8,local_10);
  FUN_00405b74(&local_14,local_8);
  FUN_005e5b04(local_14,&local_c);
  if (*(int *)PTR_DAT_007872fc == 0) {
    uVar2 = FUN_006999c8(PTR_LAB_00697be4,1,local_c);
    *(undefined4 *)PTR_DAT_007872fc = uVar2;
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_38;
  *in_FS_OFFSET = local_2c;
  puStack_24 = &LAB_006ddc51;
  puStack_28 = (undefined1 *)0x6ddc39;
  FUN_00405a00(&local_14,2,puVar1);
  puStack_28 = (undefined1 *)0x6ddc41;
  FUN_00407300(&local_c);
  puStack_28 = (undefined1 *)0x6ddc49;
  FUN_004052dc(&local_8);
  return;
}

