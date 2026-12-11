// rea decompile_all
// name: FUN_005fbe24
// address: 0x5fbe24
// body: available
// range: 0x5fbe24-0x5fbf04 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005fbe24(int *param_1,int param_2)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piStack_14;
  
  puVar2 = (ushort *)param_1[param_2 + 0x11];
  if (puVar2 == (ushort *)0x0) {
    iVar5 = *param_1;
    *(undefined4 *)(iVar5 + 0x14) = 0x34;
    *(int *)(iVar5 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  iVar6 = 0;
  iVar5 = 0;
  puVar3 = puVar2;
  do {
    if (0xff < *puVar3) {
      iVar6 = 1;
    }
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar5 < 0x40);
  if (*(int *)(puVar2 + 0x40) == 0) {
    FUN_005fbdd8(param_1,0xdb);
    if (iVar6 == 0) {
      uVar4 = 0x43;
    }
    else {
      uVar4 = 0x83;
    }
    FUN_005fbdf8(param_1,uVar4);
    FUN_005fbda8(param_1,iVar6 * 0x10 + param_2);
    piStack_14 = &DAT_00782cf8;
    iVar5 = 0;
    do {
      uVar1 = puVar2[*piStack_14];
      if (iVar6 != 0) {
        FUN_005fbda8(param_1,uVar1 >> 8);
      }
      FUN_005fbda8(param_1,uVar1 & 0xff);
      iVar5 = iVar5 + 1;
      piStack_14 = piStack_14 + 1;
    } while (iVar5 < 0x40);
    puVar2[0x40] = 1;
    puVar2[0x41] = 0;
  }
  return iVar6;
}

