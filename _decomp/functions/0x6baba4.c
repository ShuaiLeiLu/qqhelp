// rea decompile_all
// name: FUN_006baba4
// address: 0x6baba4
// body: available
// range: 0x6baba4-0x6bad09 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6babbb (push 0x6bad0a followed by fs-segment stack chaining); handler 0x6bad0a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006baba4(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  undefined4 uStack_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  local_18 = (int *)0x0;
  puStack_28 = &LAB_006bad0a;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_8 = 0;
  iVar1 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x90))();
  iVar1 = *(int *)(iVar1 + 8);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x90))();
      FUN_005ecadc(uVar2,iVar5,&local_c);
      iVar3 = (**(code **)(*local_c + 0x34))(local_c,u_tj_index_006bad20);
      if (*(int *)(in_stack_00000004 + 0x14) >> 0x1f == extraout_EDX &&
          *(int *)(in_stack_00000004 + 0x14) == iVar3) {
        uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x90))();
        FUN_005ecadc(uVar2,iVar5,&local_10);
        iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_zj_index_006bad38);
        if (*(int *)(in_stack_00000004 + 0x18) >> 0x1f == extraout_EDX_00 &&
            *(int *)(in_stack_00000004 + 0x18) == iVar3) {
          uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x90))();
          FUN_005ecadc(uVar2,iVar5,&local_14);
          iVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_type_006bad50);
          if (*(int *)(in_stack_00000004 + 0x10) >> 0x1f == extraout_EDX_01 &&
              *(int *)(in_stack_00000004 + 0x10) == iVar3) {
            uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x90))();
            FUN_005ecadc(uVar2,iVar5,&local_18);
            (**(code **)(*local_18 + 0x34))(local_18,u_bits_006bad60);
            uVar4 = FUN_00406538();
            if ((uVar4 & 1) == 1) {
              uStack_8 = CONCAT13(1,(undefined3)uStack_8);
              break;
            }
          }
        }
      }
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006bad11;
  puStack_28 = (undefined1 *)0x6bad09;
  FUN_00405f54(&local_18,PTR_DAT_005e53f8,4);
  return;
}

