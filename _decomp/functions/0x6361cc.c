// rea decompile_all
// name: FUN_006361cc
// address: 0x6361cc
// body: available
// range: 0x6361cc-0x636255 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006361cc(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  puVar5 = &LAB_006369d8;
  puVar4 = &LAB_006375bc;
  uVar3 = param_1;
  uVar2 = param_1;
  uVar1 = FUN_00636104();
  (**(code **)(*param_2 + 4))(param_2,s_AttributeSet_00636260,uVar1,puVar4,uVar3,puVar5,uVar2);
  puVar5 = &LAB_00636a28;
  puVar4 = &LAB_006375c8;
  uVar3 = param_1;
  uVar2 = param_1;
  uVar1 = FUN_00636144();
  (**(code **)(*param_2 + 4))(param_2,s_Calculated_00636278,uVar1,puVar4,uVar3,puVar5,uVar2);
  puVar5 = &LAB_00636a40;
  puVar4 = &LAB_006375d4;
  uVar3 = param_1;
  uVar2 = FUN_00636188();
  (**(code **)(*param_2 + 4))(param_2,s_Lookup_0063628c,uVar2,puVar4,param_1,puVar5,uVar3);
  return;
}

