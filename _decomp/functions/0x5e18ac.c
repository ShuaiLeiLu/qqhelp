// rea decompile_all
// name: FUN_005e18ac
// address: 0x5e18ac
// body: available
// range: 0x5e18ac-0x5e1a57 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e18cb (push 0x5e1a90 followed by fs-segment stack chaining); handler 0x5e1a90 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1913 (push 0x5e1a58 followed by fs-segment stack chaining); handler 0x5e1a58 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e18ac(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int iVar5;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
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
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  piVar4 = (int *)(in_stack_00000004 + -0x10);
  puStack_30 = &LAB_005e1a90;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  uStack_38 = 0;
  uStack_3c = 0x5e18dd;
  FUN_004077e0(PTR_PTR_0078667c,&local_18);
  local_14 = local_18;
  local_10 = CONCAT31(local_10._1_3_,0xb);
  uStack_3c = 0x5e18f7;
  FUN_005a42ac(*(undefined4 *)(in_stack_00000004 + -4),5,&local_14);
  uStack_3c = 0;
  uStack_40 = 0;
  puStack_44 = (undefined1 *)0x5e1908;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x34))(*(int **)(in_stack_00000004 + -4),0);
  puStack_48 = &LAB_005e1a58;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  iVar5 = in_stack_00000004;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_005e17f0();
  while (iVar2 != 0) {
    iVar3 = iVar2 >> 0x1f;
    if (*piVar4 == 0) {
      FUN_005a9578(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x90),iVar3,iVar5,iVar2,iVar3)
      ;
    }
    else if (*(short *)(*(int *)(in_stack_00000004 + -4) + 0x17a) == 0) {
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
      (**(code **)(*piVar1 + 0xbc))(piVar1,*piVar4,0,iVar2,iVar3);
    }
    else {
      FUN_00406a34(&local_c,PTR_DAT_005952f4,1,iVar2);
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
      (**(code **)(*piVar1 + 0xb0))(piVar1,&local_c,iVar2,0);
      if (*(short *)(*(int *)(in_stack_00000004 + -4) + 0x17a) != 0) {
        (**(code **)(*(int *)(in_stack_00000004 + -4) + 0x178))
                  (*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x17c),
                   *(undefined4 *)(in_stack_00000004 + -4),&local_c);
      }
      FUN_00599da8(*piVar4,local_c,0xffffffff,0);
    }
    FUN_005e47e0(*(undefined4 *)(in_stack_00000004 + -4),&local_1c);
    iVar5 = in_stack_00000004;
    iVar2 = FUN_005e17f0();
  }
  FUN_005e47e0(*(undefined4 *)(in_stack_00000004 + -4),&local_8);
  while (local_8 != 0) {
    piVar4 = *(int **)(*(int *)(in_stack_00000004 + -8) + 0xc);
    (**(code **)(*piVar4 + 0x38))(piVar4,local_8);
    FUN_005e47e0(*(undefined4 *)(in_stack_00000004 + -4),&local_8);
  }
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_005e1a5f;
  puStack_48 = (undefined1 *)0x5e1a57;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x3c))(*(int **)(in_stack_00000004 + -4),0);
  return;
}

