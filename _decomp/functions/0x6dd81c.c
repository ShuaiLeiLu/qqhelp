// rea decompile_all
// name: FUN_006dd81c
// address: 0x6dd81c
// body: available
// range: 0x6dd81c-0x6dda6e inclusive
// range: 0x6dda84-0x6ddaa5 inclusive
// range: 0x6ddab0-0x6ddade inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd852 (push 0x6ddadf followed by fs-segment stack chaining); handler 0x6ddadf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd860 (push 0x6ddaa6 followed by fs-segment stack chaining); handler 0x6ddaa6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd9af (push 0x6dda6f followed by fs-segment stack chaining); handler 0x6dda6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dd81c(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  int in_stack_00000004;
  undefined4 uStack_10c;
  undefined1 *puStack_108;
  undefined1 *puStack_104;
  undefined4 uStack_100;
  undefined1 *puStack_fc;
  undefined1 *puStack_f8;
  undefined4 uStack_f4;
  undefined1 *puStack_f0;
  undefined1 *puStack_ec;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined1 local_d4 [5];
  undefined1 local_cf;
  undefined1 local_ce;
  undefined1 local_c8 [16];
  undefined1 local_b8 [164];
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_dc = 0;
  local_d8 = 0;
  puStack_ec = (undefined1 *)0x6dd847;
  FUN_00405e38(local_d4,PTR_DAT_0040c508);
  puStack_f0 = &LAB_006ddadf;
  uStack_f4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_f4;
  puStack_fc = &LAB_006ddaa6;
  uStack_100 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_100;
  puStack_f8 = local_b8 + 0xb4;
  puStack_ec = local_b8 + 0xb4;
  if (*(int *)PTR_DAT_00787160 == 0) {
    puStack_104 = (undefined1 *)0x6dd879;
    puStack_f8 = local_b8 + 0xb4;
    puStack_ec = local_b8 + 0xb4;
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00787160 = uVar2;
  }
  puStack_104 = (undefined1 *)0x6dd891;
  FUN_00405374(local_c8,s_yyyy_m_d_006ddaf8);
  local_cf = 0x2d;
  puStack_104 = (undefined1 *)0x6dd8a8;
  FUN_00405374(local_b8,s_HH_MM_SS_006ddb0c);
  local_ce = 0x3a;
  puStack_104 = (undefined1 *)0x6dd8ba;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  puStack_104 = (undefined1 *)0x6dd8c4;
  piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
  puStack_104 = (undefined1 *)0x6dd8c9;
  iVar4 = (**(code **)(*piVar3 + 0x34))();
  if (-1 < iVar4 + -1) {
    local_8 = 0;
    local_10 = iVar4;
    do {
      puStack_104 = (undefined1 *)0x6dd8e8;
      uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      puStack_104 = (undefined1 *)0x6dd8f2;
      piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
      puStack_104 = (undefined1 *)0x6dd8fa;
      uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_8);
      puStack_104 = (undefined1 *)0x6dd904;
      iVar4 = FUN_00589434(uVar2,&DAT_006ddb38);
      uVar5 = iVar4 == 0;
      if (!(bool)uVar5) {
        puStack_104 = (undefined1 *)0x6dd917;
        uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
        puStack_104 = (undefined1 *)0x6dd921;
        piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
        puStack_104 = (undefined1 *)0x6dd929;
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_8);
        puStack_104 = (undefined1 *)0x6dd933;
        uVar2 = FUN_00589434(uVar2,&DAT_006ddb38);
        puStack_104 = (undefined1 *)0x6dd93e;
        FUN_00589674(uVar2,&local_d8);
        puStack_104 = (undefined1 *)0x6dd94e;
        FUN_00405cb0(local_d8,u_collecting_006ddb40);
        if ((bool)uVar5) {
          puStack_104 = (undefined1 *)0x6dd95f;
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          puStack_104 = (undefined1 *)0x6dd969;
          piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
          puStack_104 = (undefined1 *)0x6dd971;
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_8);
          puStack_104 = (undefined1 *)0x6dd97b;
          piVar3 = (int *)FUN_00589780(uVar2,s_animal_serieslist_006ddb60);
          puStack_104 = (undefined1 *)0x6dd980;
          iVar4 = (**(code **)(*piVar3 + 0x34))();
          if (-1 < iVar4 + -1) {
            local_c = 0;
            local_14 = iVar4;
            do {
              puStack_104 = (undefined1 *)0x6dd99e;
              uVar2 = FUN_0040c77c(0x14);
              *(undefined4 *)(in_stack_00000004 + -8) = uVar2;
              puStack_108 = &LAB_006dda6f;
              uStack_10c = *in_FS_OFFSET;
              *in_FS_OFFSET = &uStack_10c;
              puStack_104 = local_b8 + 0xb4;
              uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
              piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
              uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_8);
              piVar3 = (int *)FUN_00589780(uVar2,s_animal_serieslist_006ddb60);
              uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
              piVar3 = (int *)FUN_00589434(uVar2,&DAT_006ddb38);
              uVar2 = (**(code **)(*piVar3 + 0x100))();
              **(undefined4 **)(in_stack_00000004 + -8) = uVar2;
              uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
              piVar3 = (int *)FUN_00589780(uVar2,s_activity_list_006ddb20);
              uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_8);
              piVar3 = (int *)FUN_00589780(uVar2,s_animal_serieslist_006ddb60);
              uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,local_c);
              uVar2 = FUN_00589434(uVar2,&DAT_006ddb7c);
              FUN_00589674(uVar2,&local_dc);
              FUN_00405564(*(int *)(in_stack_00000004 + -8) + 4,local_dc);
              FUN_00428b94(*(undefined4 *)PTR_DAT_00787160,*(undefined4 *)(in_stack_00000004 + -8));
              *in_FS_OFFSET = uStack_10c;
              local_c = local_c + 1;
              local_14 = local_14 + -1;
            } while (local_14 != 0);
          }
        }
      }
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_ec;
  *in_FS_OFFSET = uStack_100;
  *in_FS_OFFSET = uStack_f4;
  puStack_ec = &LAB_006ddae6;
  puStack_f0 = (undefined1 *)0x6ddacd;
  FUN_00405a00(&local_dc,2,puVar1);
  puStack_f0 = (undefined1 *)0x6ddade;
  FUN_00405f08(local_d4,PTR_DAT_0040c508);
  return;
}

