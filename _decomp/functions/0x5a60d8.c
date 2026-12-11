// rea decompile_all
// name: FUN_005a60d8
// address: 0x5a60d8
// body: available
// range: 0x5a60d8-0x5a61ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a60fb (push 0x5a6200 followed by fs-segment stack chaining); handler 0x5a6200 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a60d8(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  char local_19;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_24 = 0;
  puStack_38 = &LAB_005a6200;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_10 = -1;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_2;
  local_8 = param_1;
  if (0 < *(int *)(param_1 + 0x20)) {
    iVar2 = FUN_00406858(param_2);
    if (iVar2 == 0) {
      FUN_004077e0(PTR_PTR_00787390,&local_24);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_24);
      FUN_00404c50();
    }
    if ((param_3 < 0) || (*(int *)(local_8 + 0x20) <= param_3)) {
      FUN_004077e0(PTR_PTR_00786a58,&local_28);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_28);
      FUN_00404c50();
    }
    local_18 = FUN_00406858(local_c);
    local_14 = *(int *)(local_8 + 0x14) + *(int *)(local_8 + 0x20);
    param_3 = *(int *)(local_8 + 0x14) + param_3;
    puVar1 = puStack_34;
    if (param_3 <= local_14 - local_18) {
      local_20 = ((local_14 - local_18) - param_3) + 1;
      do {
        local_19 = '\x01';
        if (-1 < local_18 + -1) {
          iVar3 = 0;
          iVar2 = local_18;
          do {
            if (local_14 <= iVar3 + param_3) break;
            if (*(char *)(*(int *)(local_8 + 4) + iVar3 + param_3) != *(char *)(local_c + iVar3)) {
              local_19 = '\0';
              break;
            }
            iVar3 = iVar3 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        if (local_19 != '\0') {
          local_10 = param_3 - *(int *)(local_8 + 0x14);
          break;
        }
        param_3 = param_3 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != 0);
    }
  }
  puStack_34 = puVar1;
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_005a6207;
  puStack_38 = (undefined1 *)0x5a61ff;
  FUN_00405300(&local_28,2,puVar1);
  return;
}

