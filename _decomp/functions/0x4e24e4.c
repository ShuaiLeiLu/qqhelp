// rea decompile_all
// name: FUN_004e24e4
// address: 0x4e24e4
// body: available
// range: 0x4e24e4-0x4e2637 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e24e4(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int in_stack_00000004;
  undefined1 *puVar6;
  undefined1 local_14 [16];
  
  piVar5 = (int *)(in_stack_00000004 + -0x14);
  FUN_004d615c(*(undefined4 *)(*piVar5 + 0x54),*piVar5 + 0x3c,*piVar5 + 0xc,*piVar5 + 0x24,
               *piVar5 + 0x1c,*piVar5 + 0x2c);
  if (*(char *)(*piVar5 + 0xc9) == '\0') {
    GetWindowRect(*(HWND *)(*piVar5 + 0x54),(LPRECT)(in_stack_00000004 + -0x10));
    FUN_0056ee18(*(undefined4 *)(*piVar5 + 0x6c),1);
    (**(code **)(*(int *)*piVar5 + 0x10))();
    uVar2 = FUN_0055aa54(in_stack_00000004 + -0x10,0);
    piVar1 = *(int **)(*(int *)(*piVar5 + 0x6c) + 0x4c);
    (**(code **)(*piVar1 + 0x40))(piVar1,uVar2);
    uVar2 = FUN_0055aa68(in_stack_00000004 + -0x10,0);
    piVar1 = *(int **)(*(int *)(*piVar5 + 0x6c) + 0x4c);
    (**(code **)(*piVar1 + 0x34))(piVar1,uVar2);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar5 + 0x6c) + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar3 + 0x14),0);
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar5 + 0x6c) + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar3 + 0x14),*(undefined4 *)(*piVar5 + 0xb4));
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar5 + 0x6c) + 0x4c));
    FUN_0043624c(*(undefined4 *)(iVar3 + 0x10),*(undefined4 *)(*piVar5 + 0xbc));
    uVar2 = (**(code **)(**(int **)(*(int *)(*piVar5 + 0x6c) + 0x4c) + 0x20))();
    puVar6 = local_14;
    uVar4 = (**(code **)(**(int **)(*(int *)(*piVar5 + 0x6c) + 0x4c) + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar6,uVar2);
    puVar6 = local_14;
    uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(*piVar5 + 0x6c) + 0x4c));
    FUN_00436ac8(uVar2,puVar6);
    *(undefined1 *)(*(int *)(*piVar5 + 0x6c) + 0x80) = 0;
  }
  else {
    FUN_0051c9dc(*(undefined4 *)(*piVar5 + 0x54),0x17,0);
  }
  return;
}

