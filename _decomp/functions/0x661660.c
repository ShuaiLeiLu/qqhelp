// rea decompile_all
// name: FUN_00661660
// address: 0x661660
// body: available
// range: 0x661660-0x66171b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x66167b (push 0x66171c followed by fs-segment stack chaining); handler 0x66171c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00661660(int *param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0066171c;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (((char)param_1[0x90] == '\0') &&
     (puVar1 = (undefined1 *)((int)register0x00000010 + -4), (*(byte *)(param_1 + 7) & 1) == 0)) {
    uVar2 = (**(code **)(*(int *)param_1[0x8c] + 0x14))();
    FUN_00661558(param_1,uVar2);
    if (-1 < *(int *)(param_1[0x91] + 8) + -1) {
      iVar4 = 0;
      local_8 = *(int *)(param_1[0x91] + 8);
      do {
        (**(code **)(*(int *)param_1[0x8c] + 0xc))((int *)param_1[0x8c],iVar4,&local_c);
        uVar2 = local_c;
        uVar3 = FUN_00428d5c(param_1[0x91],iVar4);
        FUN_0045a1e0(uVar3,uVar2);
        uVar2 = FUN_00428d5c(param_1[0x91],iVar4);
        FUN_0045a3bc(uVar2,CONCAT22(extraout_var,(short)param_1[0x1e]));
        iVar4 = iVar4 + 1;
        local_8 = local_8 + -1;
      } while (local_8 != 0);
    }
    FUN_006610b0(param_1);
    (**(code **)(*param_1 + 0x7c))();
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00661723;
  puStack_20 = (undefined1 *)0x66171b;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

