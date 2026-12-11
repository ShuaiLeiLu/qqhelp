// rea decompile_all
// name: FUN_00619da0
// address: 0x619da0
// body: available
// range: 0x619da0-0x61a0e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00619da0(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  int in_stack_00000004;
  int *piVar8;
  undefined1 *puVar9;
  undefined1 local_40 [16];
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  undefined1 local_20 [16];
  int local_10;
  uint local_c;
  uint local_8;
  
  piVar7 = (int *)(in_stack_00000004 + -4);
  if ((*(byte *)(*piVar7 + 0x58) & 2) == 0) {
    if ((*(byte *)(*piVar7 + 0x59) & 1) != 0) {
      uVar3 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x2c))();
      uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                           *(undefined4 *)(*piVar7 + 0x60));
      uVar5 = FUN_006158e0(uVar1,3);
      if (uVar3 != (uVar5 & 0xffff)) {
        uVar3 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x20))();
        uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                             *(undefined4 *)(*piVar7 + 0x60));
        uVar5 = FUN_006158e0(uVar1,4);
        if (uVar3 != (uVar5 & 0xffff)) {
          uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                               *(undefined4 *)(*piVar7 + 0x60));
          local_8 = FUN_006158e0(uVar1,2);
          local_8 = local_8 & 0xffff;
          uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                               *(undefined4 *)(*piVar7 + 0x60));
          local_c = FUN_006158e0(uVar1,4);
          local_c = local_c & 0xffff;
          local_10 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x2c))();
          iVar2 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x20))();
          iVar6 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
          FUN_0043652c(*(undefined4 *)(iVar6 + 0x14),
                       *(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x60));
          uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                               *(undefined4 *)(*piVar7 + 0x60));
          uVar3 = FUN_006158e0(uVar1,1);
          local_30 = (uVar3 & 0xffff) + *(int *)(*piVar7 + 0x48);
          uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                               *(undefined4 *)(*piVar7 + 0x60));
          uVar3 = FUN_006158e0(uVar1,3);
          local_28 = (uVar3 & 0xffff) + local_30;
          for (; local_30 < *(int *)(*piVar7 + 0x50); local_30 = local_30 + local_10) {
            local_2c = *(int *)(*piVar7 + 0x4c) + local_8;
            local_24 = local_2c + local_c;
            for (; local_2c < *(int *)(*piVar7 + 0x54); local_2c = local_2c + iVar2) {
              uVar1 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
              FUN_00436904(uVar1,&local_30);
              local_24 = local_24 + iVar2;
            }
            local_28 = local_28 + local_10;
          }
          return;
        }
      }
    }
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    FUN_00617fa4(uVar1,*piVar7 + 0x48,local_40);
    puVar9 = local_40;
    uVar1 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
    FUN_00436904(uVar1,puVar9);
  }
  else if ((*(byte *)(*piVar7 + 0x59) & 1) == 0) {
    uVar1 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
    FUN_00436eac(uVar1,local_40);
    puVar9 = local_40;
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    FUN_00617fa4(uVar1,puVar9,local_20);
    puVar9 = local_20;
    uVar1 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x70));
    uVar4 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
    FUN_0043679c(uVar4,local_20,uVar1,puVar9);
  }
  else {
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    local_8 = FUN_006158e0(uVar1,2);
    local_8 = local_8 & 0xffff;
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    local_c = FUN_006158e0(uVar1,4);
    local_c = local_c & 0xffff;
    local_10 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x2c))();
    iVar2 = (**(code **)(**(int **)(*piVar7 + 0x40) + 0x20))();
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    uVar3 = FUN_006158e0(uVar1,1);
    local_30 = (uVar3 & 0xffff) + *(int *)(*piVar7 + 0x48);
    uVar1 = FUN_0061964c(*(undefined4 *)(*(int *)(*piVar7 + 0x40) + 0x2c),
                         *(undefined4 *)(*piVar7 + 0x60));
    uVar3 = FUN_006158e0(uVar1,3);
    local_28 = (uVar3 & 0xffff) + local_30;
    for (; local_30 < *(int *)(*piVar7 + 0x50); local_30 = local_30 + local_10) {
      local_2c = *(int *)(*piVar7 + 0x4c) + local_8;
      local_24 = local_2c + local_c;
      for (; local_2c < *(int *)(*piVar7 + 0x54); local_2c = local_2c + iVar2) {
        piVar8 = &local_30;
        uVar1 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x70));
        uVar4 = FUN_0043b8dc(*(undefined4 *)(*piVar7 + 0x68));
        FUN_0043679c(uVar4,&local_30,uVar1,piVar8);
        local_24 = local_24 + iVar2;
      }
      local_28 = local_28 + local_10;
    }
  }
  return;
}

