// rea decompile_all
// name: FUN_00652614
// address: 0x652614
// body: available
// range: 0x652614-0x6527a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x652633 (push 0x6527a2 followed by fs-segment stack chaining); handler 0x6527a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00652614(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined4 *in_stack_ffffffb4;
  int *in_stack_ffffffbc;
  undefined4 *puVar3;
  undefined4 local_28;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_006527a2;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = 0x65263d;
  uVar1 = FUN_0063f670(param_1);
  if ((char)uVar1 != '\0') {
    local_28 = 0x65264b;
    uVar1 = FUN_00652804(param_1,&local_c);
    if (local_c != 0) {
      local_28 = 0x65265c;
      FUN_0063cee8(*(undefined4 *)(param_1 + 0x1c8));
      local_28 = 0x652666;
      FUN_00652804(param_1,&local_10);
      local_28 = 0x652674;
      iVar2 = FUN_0063ce58(*(undefined4 *)(param_1 + 0x1c8),local_10);
      if (iVar2 == 0) {
        local_28 = 0x652691;
        FUN_004052dc(&local_8);
      }
      else {
        local_28 = 0x652684;
        FUN_0063cb3c(iVar2,&local_8);
      }
      goto LAB_00652757;
    }
  }
  local_28 = CONCAT31((int3)((uint)uVar1 >> 8),DAT_006527b0);
  puVar3 = &local_8;
  FUN_00652248(param_1,(int)register0x00000010 + -0x18);
  FUN_00405564((int)register0x00000010 + -0x14,unaff_ESI);
  FUN_00413aa4(unaff_EBX,&DAT_006527c8,&DAT_006527bc,puVar3);
  FUN_00413aa4(local_8,s_DESC_006527d4,0,&local_1c,DAT_006527b0);
  FUN_00405374(&local_8,local_1c);
  FUN_00413aa4(local_8,&DAT_006527e4,0,&local_20,DAT_006527b0);
  FUN_00405374(&local_8,local_20);
  in_stack_ffffffbc = &local_24;
  FUN_00413aa4(local_8,&DAT_006527f4,0,in_stack_ffffffbc,DAT_006527b0);
  FUN_00405374(&local_8,local_24);
  in_stack_ffffffb4 = &local_28;
  FUN_00413aa4(local_8,&DAT_00652800,0,in_stack_ffffffb4,DAT_006527b0);
  FUN_00405374(&local_8,local_28);
LAB_00652757:
  (**(code **)(**(int **)(param_1 + 0x1c4) + 8))();
  FUN_00642660(param_1,*(undefined4 *)(param_1 + 0x1c4),local_8);
  *in_FS_OFFSET = (int)in_stack_ffffffb4;
  FUN_00405300(&local_28,4,in_stack_ffffffbc,&LAB_006527a9);
  FUN_004059e8((int)register0x00000010 + -0x18);
  FUN_00405300((int)register0x00000010 + -0x14,4);
  return;
}

