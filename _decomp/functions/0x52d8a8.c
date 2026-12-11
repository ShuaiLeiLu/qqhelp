// rea decompile_all
// name: FUN_0052d8a8
// address: 0x52d8a8
// body: available
// range: 0x52d8a8-0x52d982 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052d8a8(int param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  int local_28;
  int iStack_24;
  int local_20;
  int iStack_1c;
  undefined1 auStack_18 [16];
  
  if ((*(int *)(param_1 + 0x54) != 0) || (*(int *)(param_1 + 0x68) == 0)) {
    FUN_0052d784(param_1,&local_28);
    if (*(int *)(param_1 + 0x68) == 0) {
      uVar3 = FUN_0043b30c(PTR_LAB_00434d90,1);
      *(undefined4 *)(param_1 + 0x68) = uVar3;
    }
    (**(code **)(**(int **)(param_1 + 0x68) + 0x40))(*(int **)(param_1 + 0x68),local_20 - local_28);
    (**(code **)(**(int **)(param_1 + 0x68) + 0x34))
              (*(int **)(param_1 + 0x68),iStack_1c - iStack_24);
    FUN_0043c8ec(*(undefined4 *)(param_1 + 0x68),7);
    iVar1 = *(int *)(param_1 + 0x4c);
    if (*(short *)(iVar1 + 0x7a) == 0) {
      uVar5 = 0xff;
      uVar3 = (**(code **)(**(int **)(param_1 + 0x68) + 0x20))();
      puVar6 = auStack_18;
      piVar2 = *(int **)(param_1 + 0x68);
      uVar4 = (**(code **)(*piVar2 + 0x2c))();
      FUN_00407b64(0,0,uVar4,puVar6,uVar3);
      FUN_005239c8(piVar2,auStack_18,0xffff,uVar5);
    }
    else {
      uVar3 = *(undefined4 *)(param_1 + 0x68);
      uVar7 = 1;
      uVar4 = (**(code **)(**(int **)(param_1 + 0x68) + 0x20))();
      puVar6 = auStack_18;
      uVar5 = (**(code **)(**(int **)(param_1 + 0x68) + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar6,uVar4);
      (**(code **)(iVar1 + 0x78))(*(undefined4 *)(iVar1 + 0x7c),iVar1,auStack_18,uVar7,uVar3);
    }
  }
  return;
}

