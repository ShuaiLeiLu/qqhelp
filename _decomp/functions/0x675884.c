// rea decompile_all
// name: FUN_00675884
// address: 0x675884
// body: available
// range: 0x675884-0x6759b0 inclusive
// range: 0x6759bb-0x675ace inclusive
// range: 0x675ad9-0x675b13 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6758a3 (push 0x675b14 followed by fs-segment stack chaining); handler 0x675b14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6758f0 (push 0x6759b1 followed by fs-segment stack chaining); handler 0x6759b1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x675a0c (push 0x675acf followed by fs-segment stack chaining); handler 0x675acf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00675884(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_00675b14;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x6758b4;
  local_8 = param_1;
  iVar3 = FUN_0050a034(*(undefined4 *)(param_1 + 0x3a8));
  if (iVar3 == 0) {
    puStack_30 = (undefined1 *)0x6758d8;
    iVar3 = (**(code **)(**(int **)(*(int *)(local_8 + 0x3bc) + 0x218) + 0x14))();
    if (-1 < iVar3 + -1) {
      local_c = iVar3 + -1;
      do {
        puStack_34 = &LAB_006759b1;
        uStack_38 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_38;
        piVar4 = *(int **)(*(int *)(local_8 + 0x3bc) + 0x218);
        puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
        piVar4 = (int *)(**(code **)(*piVar4 + 0x18))(piVar4,local_c);
        if (*piVar4 == 0x28) {
LAB_0067593a:
          *in_FS_OFFSET = uStack_38;
        }
        else {
          piVar4 = *(int **)(*(int *)(local_8 + 0x3bc) + 0x218);
          puVar5 = (undefined4 *)(**(code **)(*piVar4 + 0x18))(piVar4,local_c);
          iVar3 = FUN_007087d8(*(undefined4 *)PTR_DAT_0078692c,*puVar5);
          if (*(char *)(iVar3 + 4) != '\0') goto LAB_0067593a;
          piVar4 = *(int **)(*(int *)(local_8 + 0x3bc) + 0x218);
          (**(code **)(*piVar4 + 0xc))(piVar4,local_c,&local_10);
          uVar2 = local_10;
          piVar4 = *(int **)(*(int *)(local_8 + 0x3bc) + 0x218);
          uVar6 = (**(code **)(*piVar4 + 0x18))(piVar4,local_c);
          piVar4 = *(int **)(*(int *)(local_8 + 0x3c0) + 0x218);
          (**(code **)(*piVar4 + 0x3c))(piVar4,uVar2,uVar6);
          piVar4 = *(int **)(*(int *)(local_8 + 0x3bc) + 0x218);
          (**(code **)(*piVar4 + 0x48))(piVar4,local_c);
          *in_FS_OFFSET = uStack_38;
        }
        local_c = local_c + -1;
      } while (local_c != -1);
    }
    puStack_30 = (undefined1 *)0x6759db;
    FUN_006761a4(local_8,*(undefined4 *)(local_8 + 0x3bc),0);
  }
  else if (iVar3 == 1) {
    puStack_30 = (undefined1 *)0x6759f4;
    iVar3 = (**(code **)(**(int **)(*(int *)(local_8 + 0x3ec) + 0x218) + 0x14))();
    if (-1 < iVar3 + -1) {
      local_c = iVar3 + -1;
      do {
        puStack_34 = &LAB_00675acf;
        uStack_38 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_38;
        piVar4 = *(int **)(*(int *)(local_8 + 0x3ec) + 0x218);
        puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
        piVar4 = (int *)(**(code **)(*piVar4 + 0x18))(piVar4,local_c);
        if (*piVar4 == 0x28) {
LAB_00675a58:
          *in_FS_OFFSET = uStack_38;
        }
        else {
          piVar4 = *(int **)(*(int *)(local_8 + 0x3ec) + 0x218);
          puVar5 = (undefined4 *)(**(code **)(*piVar4 + 0x18))(piVar4,local_c);
          piVar4 = (int *)FUN_007003e0(*(undefined4 *)PTR_DAT_0078692c,*puVar5);
          if (*(char *)(*piVar4 + 0x27) != '\0') goto LAB_00675a58;
          piVar4 = *(int **)(*(int *)(local_8 + 0x3ec) + 0x218);
          (**(code **)(*piVar4 + 0xc))(piVar4,local_c,&local_14);
          uVar2 = local_14;
          piVar4 = *(int **)(*(int *)(local_8 + 0x3ec) + 0x218);
          uVar6 = (**(code **)(*piVar4 + 0x18))(piVar4,local_c);
          piVar4 = *(int **)(*(int *)(local_8 + 0x3f0) + 0x218);
          (**(code **)(*piVar4 + 0x3c))(piVar4,uVar2,uVar6);
          piVar4 = *(int **)(*(int *)(local_8 + 0x3ec) + 0x218);
          (**(code **)(*piVar4 + 0x48))(piVar4,local_c);
          *in_FS_OFFSET = uStack_38;
        }
        local_c = local_c + -1;
      } while (local_c != -1);
    }
    puStack_30 = (undefined1 *)0x675af9;
    FUN_006761a4(local_8,*(undefined4 *)(local_8 + 0x3ec),0);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00675b1b;
  puStack_28 = (undefined1 *)0x675b13;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

