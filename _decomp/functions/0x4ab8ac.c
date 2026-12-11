// rea decompile_all
// name: FUN_004ab8ac
// address: 0x4ab8ac
// body: available
// range: 0x4ab8ac-0x4aba5c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ab8d0 (push 0x4aba5d followed by fs-segment stack chaining); handler 0x4aba5d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ab8ac(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  float in_stack_00000008;
  uint in_stack_0000000c;
  int in_stack_00000010;
  undefined4 in_stack_00000014;
  undefined2 in_stack_00000018;
  undefined4 in_stack_0000001c;
  char cVar3;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  int local_40;
  undefined1 local_3c;
  int local_38;
  undefined1 local_34;
  int local_30;
  undefined1 local_2c;
  undefined4 local_28;
  float10 local_24;
  float10 *local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_10 = 0;
  puStack_54 = &LAB_004aba5d;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x217) == '\0') {
    iVar2 = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
    cVar3 = (char)((longlong)((ulonglong)in_stack_0000000c & 0xffffffff000000ff) / (longlong)iVar2);
    local_c = (**(code **)(**(int **)(param_1 + 0x21c) + 0x14))();
    local_5 = FUN_0047f108();
    local_5 = cVar3 + local_5;
    if (*(short *)(param_1 + 0x1ba) != 0) {
      (**(code **)(param_1 + 0x1b8))
                (*(undefined4 *)(param_1 + 0x1bc),param_1,*(undefined4 *)(param_1 + 0x4c),
                 in_stack_00000008,local_5,(short)in_stack_0000000c,in_stack_00000010,
                 in_stack_00000014,in_stack_00000018,in_stack_0000001c);
    }
    puVar1 = puStack_50;
    if (*(int *)PTR_DAT_007864fc != 0) {
      FUN_00492b24(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x31c),in_stack_0000000c & 0xff);
      FUN_00492b24(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 800),local_5);
      local_24 = (float10)in_stack_00000008;
      local_18 = &local_24;
      local_14 = 3;
      FUN_004aaed8(7,&local_18,0,&local_10);
      FUN_0045a1e0(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x318),local_10);
      local_40 = (in_stack_00000010 / 0x3c) / 0x3c;
      local_3c = 0;
      local_38 = (in_stack_00000010 / 0x3c) % 0x3c;
      local_34 = 0;
      local_30 = (in_stack_00000010 % 0x3c) % 0x3c;
      local_2c = 0;
      FUN_004aaed8(8,&local_40,2,&local_28);
      FUN_0045a1e0(*(undefined4 *)(*(int *)PTR_DAT_007864fc + 0x314),local_28);
      puVar1 = puStack_50;
    }
  }
  puStack_50 = puVar1;
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_004aba64;
  puStack_54 = (undefined1 *)0x4aba54;
  FUN_004052dc(&local_28,uStack_58,puVar1);
  puStack_54 = (undefined1 *)0x4aba5c;
  FUN_004052dc(&local_10);
  return;
}

