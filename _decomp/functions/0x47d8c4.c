// rea decompile_all
// name: FUN_0047d8c4
// address: 0x47d8c4
// body: available
// range: 0x47d8c4-0x47d9dd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47d8de (push 0x47d9de followed by fs-segment stack chaining); handler 0x47d9de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047d8c4(int *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_2c = &LAB_0047d9de;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)((int)param_1 + 0x39) == '\0') {
    if (param_1[0xd] == 0) {
      puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
      iVar2 = FUN_0047d670(PTR_PTR_0047ca6c,1,0x100);
      param_1[0xd] = iVar2;
    }
    else {
      FUN_0047d610();
    }
    iVar2 = (**(code **)(*param_1 + 0x14))();
    if (-1 < iVar2 + -1) {
      local_8 = 0;
      local_10 = iVar2;
      do {
        (**(code **)(*param_1 + 0xc))(param_1,local_8,&local_c);
        uVar3 = FUN_0042b2b0(param_1);
        FUN_004054c4(&local_14,uVar3);
        iVar2 = FUN_004132b0(local_14,local_c);
        if (iVar2 != 0) {
          if (*(char *)((int)param_1 + 0x1e) == '\0') {
            FUN_004057fc(local_c,1,iVar2 + -1,&local_1c);
            FUN_0040c978(local_1c,&local_18);
            FUN_00405374(&local_c,local_18);
          }
          else {
            FUN_004057fc(local_c,1,iVar2 + -1,&local_c);
          }
          FUN_0047d5b0(param_1[0xd],local_c,local_8);
        }
        local_8 = local_8 + 1;
        local_10 = local_10 + -1;
      } while (local_10 != 0);
    }
    *(undefined1 *)((int)param_1 + 0x39) = 1;
    puVar1 = puStack_28;
  }
  puStack_28 = puVar1;
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0047d9e5;
  puStack_2c = (undefined1 *)0x47d9d5;
  FUN_00405300(&local_1c,3,puVar1);
  puStack_2c = (undefined1 *)0x47d9dd;
  FUN_004052dc(&local_c);
  return;
}

