// rea decompile_all
// name: FUN_005f59d0
// address: 0x5f59d0
// body: available
// range: 0x5f59d0-0x5f5aef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f59d0(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x2c);
  param_1[0x73] = (int)puVar2;
  *puVar2 = FUN_005f58b4;
  puVar2[3] = &LAB_005f59c0;
  puVar2[8] = 0;
  puVar2[10] = 0;
  if (param_1[0x1e] != 3) {
    *(undefined4 *)(*param_1 + 0x14) = 0x2f;
    (**(code **)*param_1)();
  }
  uVar3 = (**(code **)param_1[1])(param_1,1,0x80);
  puVar2[6] = uVar3;
  iVar4 = 0;
  do {
    uVar3 = (**(code **)(param_1[1] + 4))(param_1,1,0x1000);
    *(undefined4 *)(puVar2[6] + iVar4 * 4) = uVar3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x20);
  puVar2[7] = 1;
  if (param_1[0x1b] == 0) {
    puVar2[4] = 0;
  }
  else {
    iVar4 = param_1[0x18];
    if (iVar4 < 8) {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x38;
      *(undefined4 *)(iVar1 + 0x18) = 8;
      (**(code **)*param_1)();
    }
    if (0x100 < iVar4) {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x39;
      *(undefined4 *)(iVar1 + 0x18) = 0x100;
      (**(code **)*param_1)();
    }
    uVar3 = (**(code **)(param_1[1] + 8))(param_1,1,iVar4,3);
    puVar2[4] = uVar3;
    puVar2[5] = iVar4;
  }
  if (param_1[0x16] != 0) {
    param_1[0x16] = 2;
  }
  if (param_1[0x16] == 2) {
    uVar3 = (**(code **)(param_1[1] + 4))(param_1,1,param_1[0x1c] * 6 + 0xc);
    puVar2[8] = uVar3;
    FUN_005f57f8(param_1);
  }
  return;
}

