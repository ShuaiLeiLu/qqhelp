// rea decompile_all
// name: FUN_004f6aa4
// address: 0x4f6aa4
// body: available
// range: 0x4f6aa4-0x4f6b53 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f6aa4(int param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  local_20 = *param_2;
  uStack_1c = param_2[1];
  uStack_18 = param_2[2];
  uStack_14 = param_2[3];
  if (*(int *)(param_1 + 0x78) != 0) {
    (**(code **)(**(int **)(param_3 + 0xc) + 8))
              (*(int **)(param_3 + 0xc),*(undefined4 *)(*(int *)(param_1 + 0x78) + 0x68));
  }
  puVar8 = &local_20;
  puVar9 = &local_20;
  FUN_00436648(*(undefined4 *)(param_3 + 0x14),1);
  if (*(int *)(param_1 + 0x78) == 0) {
    uVar2 = 1;
  }
  else {
    iVar1 = FUN_00423e04(*(int *)(param_1 + 0x78),s_Alignment_004f6b5c);
    uVar2 = FUN_0051cb74(*(undefined4 *)(param_1 + 0x78),(&DAT_0077adf0)[iVar1]);
    uVar2 = uVar2 | 0x10;
  }
  iVar1 = *(int *)(param_1 + 0x6c);
  if (*(int *)(iVar1 + 0x44) == 0) {
    uVar6 = 5;
    uVar4 = 0;
    uVar3 = 0;
    uVar5 = FUN_0040579c(*(undefined4 *)(param_1 + 8));
    FUN_00511c04(param_3,uVar5,1,uVar3,uVar4,iVar1,uVar6,puVar9);
  }
  else {
    uVar5 = *(undefined4 *)(param_1 + 0x6c);
    uVar7 = 0;
    uVar6 = 0;
    uVar3 = (**(code **)(**(int **)(param_1 + 0x78) + 0x50))();
    uVar4 = FUN_0040579c(*(undefined4 *)(param_1 + 8));
    FUN_00511c04(param_3,uVar4,uVar3,uVar6,uVar7,uVar5,uVar2,puVar8);
  }
  return;
}

