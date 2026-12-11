// rea decompile_all
// name: FUN_006de818
// address: 0x6de818
// body: available
// range: 0x6de818-0x6deb6f inclusive
// range: 0x6deb7a-0x6deb94 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6de831 (push 0x6deb95 followed by fs-segment stack chaining); handler 0x6deb95 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6de83f (push 0x6deb70 followed by fs-segment stack chaining); handler 0x6deb70 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006de818(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_006deb95;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006deb70;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
  iVar4 = (**(code **)(*piVar3 + 0x34))();
  if (-1 < iVar4 + -1) {
    iVar8 = 0;
    do {
      uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
      uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
      iVar5 = FUN_00589434(uVar2,&DAT_006debc4);
      if (iVar5 != 0) {
        uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
        piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
        uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
        piVar3 = (int *)FUN_00589434(uVar2,&DAT_006debc4);
        iVar5 = (**(code **)(*piVar3 + 0x100))();
        if (iVar5 - 1000U < 200) {
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          uVar2 = FUN_00589434(uVar2,s_tcName_006dec54);
          FUN_00589674(uVar2,&local_14);
          uVar2 = local_14;
          uVar6 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar6,s_spriteConflist_006debac);
          uVar6 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          uVar6 = FUN_00589434(uVar6,&DAT_006debc4);
          FUN_00589674(uVar6,&local_18);
          FUN_00405ba0(&local_18,u__tcName_006dec60);
          (**(code **)(*DAT_0078dbd8 + 0x50))(DAT_0078dbd8,local_18,uVar2);
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          piVar3 = (int *)FUN_00589434(uVar2,&DAT_006dec78);
          iVar5 = (**(code **)(*piVar3 + 0x100))();
          iVar7 = iVar5 >> 0x1f;
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8,*piVar3,iVar5,iVar7);
          uVar2 = FUN_00589434(uVar2,&DAT_006debc4);
          FUN_00589674(uVar2,&local_1c);
          FUN_00405ba0(&local_1c,u__yiji_006dec84);
          (**(code **)(*DAT_0078dbd8 + 0x38))(DAT_0078dbd8,local_1c);
        }
        else if (iVar5 - 10000U < 100) {
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          piVar3 = (int *)FUN_00589434(uVar2,s_maxExp_006debd0);
          iVar5 = (**(code **)(*piVar3 + 0x100))();
          iVar7 = iVar5 >> 0x1f;
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8,*piVar3,iVar5,iVar7);
          uVar2 = FUN_00589434(uVar2,&DAT_006debc4);
          FUN_00589674(uVar2,&local_8);
          FUN_00405ba0(&local_8,u__maxExp_006debdc);
          (**(code **)(*DAT_0078dbd8 + 0x38))(DAT_0078dbd8,local_8);
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          piVar3 = (int *)FUN_00589434(uVar2,s_cellNum_006debf4);
          iVar5 = (**(code **)(*piVar3 + 0x100))();
          iVar7 = iVar5 >> 0x1f;
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8,*piVar3,iVar5,iVar7);
          uVar2 = FUN_00589434(uVar2,&DAT_006debc4);
          FUN_00589674(uVar2,&local_c);
          FUN_00405ba0(&local_c,u__cellNum_006dec00);
          (**(code **)(*DAT_0078dbd8 + 0x38))(DAT_0078dbd8,local_c);
        }
        else if (iVar5 - 20000U < 1000) {
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8);
          piVar3 = (int *)FUN_00589434(uVar2,s_maxSpriteExp_006dec1c);
          iVar5 = (**(code **)(*piVar3 + 0x100))();
          iVar7 = iVar5 >> 0x1f;
          uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
          piVar3 = (int *)FUN_00589780(uVar2,s_spriteConflist_006debac);
          uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,iVar8,*piVar3,iVar5,iVar7);
          uVar2 = FUN_00589434(uVar2,&DAT_006debc4);
          FUN_00589674(uVar2,&local_10);
          FUN_00405ba0(&local_10,u__maxSpriteExp_006dec30);
          (**(code **)(*DAT_0078dbd8 + 0x38))(DAT_0078dbd8,local_10);
        }
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006deb9c;
  puStack_30 = (undefined1 *)0x6deb94;
  FUN_00405a00(&local_1c,6,puVar1);
  return;
}

