// rea decompile_all
// name: FUN_0061de00
// address: 0x61de00
// body: available
// range: 0x61de00-0x61df4c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61de1b (push 0x61df4d followed by fs-segment stack chaining); handler 0x61df4d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061de00(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *in_FS_OFFSET;
  int *piStack_34;
  undefined4 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = (undefined4 *)&LAB_0061df4d;
  piStack_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&piStack_34;
  iVar2 = FUN_005e357c(*(undefined4 *)(param_1 + 0x10));
  FUN_005c4a1c(*(undefined4 *)(iVar2 + 0xc),s_Set_Cookie_0061df64,&local_18);
  if (local_18 != 0) {
    iVar2 = FUN_005e357c(*(undefined4 *)(param_1 + 0x10));
    iVar2 = (**(code **)(**(int **)(iVar2 + 0xc) + 0x14))();
    if (-1 < iVar2 + -1) {
      iVar4 = 0;
      local_14 = iVar2;
      do {
        iVar2 = FUN_005e357c(*(undefined4 *)(param_1 + 0x10));
        (**(code **)(**(int **)(iVar2 + 0xc) + 0xc))(*(int **)(iVar2 + 0xc),iVar4,&local_1c);
        iVar2 = FUN_004058e0(s_Set_Cookie_0061df64,local_1c);
        if (0 < iVar2) {
          iVar2 = FUN_005e357c(*(undefined4 *)(param_1 + 0x10));
          (**(code **)(**(int **)(iVar2 + 0xc) + 0xc))(*(int **)(iVar2 + 0xc),iVar4,&local_8);
          puStack_30 = &local_c;
          piStack_34 = (int *)0x61deb4;
          FUN_0061dd18(local_8,&DAT_0061df84,&DAT_0061df78);
          piStack_34 = &local_10;
          FUN_0061dd18(local_8,&DAT_0061df78,&DAT_0061df90);
          if (local_10 == 0) {
            iVar2 = FUN_004058e0(&DAT_0061df90,local_8);
            if (iVar2 == 0) {
              iVar2 = FUN_004058e0(&DAT_0061df78,local_8);
              iVar3 = FUN_0040559c(local_8);
              FUN_00416c3c(local_8,iVar3 - iVar2,&local_10);
            }
          }
          if (local_10 != 0) {
            FUN_0042afa4(*(undefined4 *)(param_1 + 0x3c),local_c,local_10);
          }
        }
        iVar4 = iVar4 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = (int)piStack_34;
  puStack_2c = &LAB_0061df54;
  puStack_30 = (undefined4 *)0x61df3f;
  FUN_00405300(&local_1c,2,puVar1);
  puStack_30 = (undefined4 *)0x61df4c;
  FUN_00405300(&local_10,3);
  return;
}

