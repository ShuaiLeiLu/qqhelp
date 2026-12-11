// rea decompile_all
// name: FUN_0064bbe0
// address: 0x64bbe0
// body: available
// range: 0x64bbe0-0x64be22 inclusive
// range: 0x64be5b-0x64be70 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64bbf7 (push 0x64be9b followed by fs-segment stack chaining); handler 0x64be9b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64bc20 (push 0x64be71 followed by fs-segment stack chaining); handler 0x64be71 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64bcb0 (push 0x64be34 followed by fs-segment stack chaining); handler 0x64be34 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64bcd0 (push 0x64be23 followed by fs-segment stack chaining); handler 0x64be23 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064bbe0(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  int in_stack_00000004;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  int *piStack_44;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_0064be9b;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = PTR_PTR_006450e4;
  puStack_34 = (undefined1 *)0x64bc12;
  local_8 = FUN_00429f1c(PTR_PTR_006452a8,1,*(undefined4 *)(in_stack_00000004 + -4));
  puStack_34 = &LAB_0064be71;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = &local_c;
  uStack_40 = 0x64bc35;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405564(&local_10,*(undefined4 *)(in_stack_00000004 + -8));
  uStack_40 = 0x64bc42;
  FUN_0064a30c(local_8,local_10,1);
  uStack_40 = 0x64bc53;
  FUN_00649fe0(local_8,*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c));
  uStack_40 = 0x64bc5e;
  FUN_00405b74(&local_14,local_c);
  uStack_40 = local_14;
  piStack_44 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x30);
  puStack_48 = (undefined1 *)0x64bc71;
  (**(code **)(*piStack_44 + 0x30))();
  puStack_48 = (undefined1 *)0x64bc76;
  FUN_00407410();
  if (*(char *)(in_stack_00000004 + -9) != '\0') {
LAB_0064be5b:
    puVar1 = puStack_3c;
    *in_FS_OFFSET = piStack_44;
    puStack_3c = (undefined4 *)&LAB_0064be78;
    uStack_40 = 0x64be70;
    FUN_004043ac(local_8,piStack_44,puVar1);
    return;
  }
  if (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x34) == 0) {
    bVar6 = true;
    puStack_48 = (undefined1 *)0x64bc9f;
    FUN_00405cb0(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x38));
    if (bVar6) goto LAB_0064be5b;
  }
  puStack_4c = &LAB_0064be34;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x64bcc5;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x3c))(*(int **)(in_stack_00000004 + -4),4,1);
  puStack_58 = &LAB_0064be23;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00649db8(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c));
  iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c));
  iVar3 = FUN_00429bc8(local_8);
  if (iVar2 == iVar3) {
    iVar2 = FUN_00429bc8(local_8);
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064ae5c();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064aec4(uVar5,uVar4);
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064b304();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064b364(uVar5,uVar4);
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064b038();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064b098(uVar5,uVar4);
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064b244();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064b2a4(uVar5,uVar4);
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064b168();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064b1d8(uVar5,uVar4);
        FUN_0064a60c(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x4c),iVar3);
        uVar4 = FUN_0064ad2c();
        uVar5 = FUN_0064a60c(local_8,iVar3);
        FUN_0064adc4(uVar5,uVar4);
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &DAT_0064be2a;
  puStack_58 = (undefined1 *)0x64be22;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x3c))(*(int **)(in_stack_00000004 + -4),4,0);
  return;
}

