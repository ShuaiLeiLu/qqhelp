// rea decompile_all
// name: FUN_00498540
// address: 0x498540
// body: available
// range: 0x498540-0x498660 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x498567 (push 0x498661 followed by fs-segment stack chaining); handler 0x498661 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00498540(int *param_1,uint *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  uint *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  uint local_31 [5];
  int local_1d;
  undefined4 local_15;
  undefined4 local_11;
  undefined4 local_d;
  byte local_9;
  undefined4 local_8;
  
  puStack_44 = (undefined1 *)((int)local_31 + 0x2d);
  local_8 = 0;
  puVar3 = local_31;
  for (iVar2 = 10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_2;
    param_2 = param_2 + 1;
    puVar3 = puVar3 + 1;
  }
  puStack_48 = &LAB_00498661;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puVar1 = (undefined1 *)((int)local_31 + 0x2d);
  if ((local_31[0] & 4) == 0) {
    if ((char)param_1[0x91] == '\0') {
      FUN_00496590(param_1[0x8b],local_31[1]);
      puVar1 = puStack_44;
    }
    else {
      puVar1 = (undefined1 *)((int)local_31 + 0x2d);
      if ((-1 < (int)local_31[1]) &&
         (puVar1 = (undefined1 *)((int)local_31 + 0x2d), local_31[2] == 0)) {
        puStack_44 = (undefined1 *)((int)local_31 + 0x2d);
        local_9 = FUN_004984f4(local_31[0]);
        iVar2 = param_1[0xa3];
        *(uint *)(iVar2 + 0x18) = local_31[1];
        *(undefined4 *)(iVar2 + 0xc) = local_11;
        (**(code **)(**(int **)(iVar2 + 8) + 0x44))();
        if (((local_9 & 1) == 0) || (local_1d == 0)) {
          FUN_004052dc(&local_8);
        }
        else {
          FUN_0040dfc4(local_1d,&local_8);
        }
        FUN_00405330(param_1[0xa3] + 0x24,local_8);
        if ((local_9 & 2) != 0) {
          *(undefined4 *)(param_1[0xa3] + 0x10) = local_15;
        }
        if ((local_9 & 0x10) != 0) {
          *(undefined4 *)(param_1[0xa3] + 0x14) = local_d;
        }
        (**(code **)(*param_1 + 0x114))(param_1,param_1[0xa3],local_9);
        puVar1 = puStack_44;
      }
    }
  }
  puStack_44 = puVar1;
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_00498668;
  puStack_48 = (undefined1 *)0x498660;
  FUN_004052dc(&local_8,uStack_4c,puVar1);
  return;
}

