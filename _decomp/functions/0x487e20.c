// rea decompile_all
// name: FUN_00487e20
// address: 0x487e20
// body: available
// range: 0x487e20-0x487eec inclusive
// range: 0x487ef4-0x487f1f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x487eb9 (push 0x487eed followed by fs-segment stack chaining); handler 0x487eed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00487e20(int *param_1,char param_2)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_14;
  int local_10;
  char local_9;
  undefined4 local_8;
  
  if ((param_2 == '\0') || ((*(byte *)(param_1 + 7) & 1) == 0)) {
    if ((char)param_1[0x28] != param_2) {
      *(char *)(param_1 + 0x28) = param_2;
      local_9 = param_2;
      local_8 = param_1;
      if (-1 < *(int *)(param_1[0x14] + 8) + -1) {
        local_10 = 0;
        local_14 = *(int *)(param_1[0x14] + 8);
        do {
          puStack_18 = (undefined1 *)0x487e95;
          uVar2 = FUN_00428d5c(local_8[0x14],local_10);
          puStack_18 = (undefined1 *)0x487ea0;
          cVar1 = FUN_00404544(uVar2,PTR_LAB_004877f0);
          if (cVar1 != '\0') {
            *(undefined1 *)(local_8 + 0x2c) = 1;
            puStack_1c = &LAB_00487eed;
            uStack_20 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_20;
            puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
            piVar3 = (int *)FUN_00428d5c(local_8[0x14],local_10);
            (**(code **)(*piVar3 + 0x80))(piVar3,local_9);
            *in_FS_OFFSET = uStack_20;
            *(undefined1 *)(local_8 + 0x2c) = 0;
            return;
          }
          local_10 = local_10 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      puStack_18 = (undefined1 *)0x487f04;
      (**(code **)(*local_8 + 0x30))();
      if (local_8[0x32] != -1) {
        puStack_18 = (undefined1 *)0x487f1c;
        FUN_00487f8c(local_8,local_8[0x32]);
      }
    }
  }
  else {
    *(char *)((int)param_1 + 0xa1) = param_2;
  }
  return;
}

