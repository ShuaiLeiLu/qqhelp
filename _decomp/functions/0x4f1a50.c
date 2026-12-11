// rea decompile_all
// name: FUN_004f1a50
// address: 0x4f1a50
// body: available
// range: 0x4f1a50-0x4f1b63 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f1a50(int param_1)

{
  int *piVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  byte bVar5;
  uint auStack_1820 [1532];
  undefined1 uStack_30;
  undefined4 uStack_2c;
  undefined1 uStack_28;
  undefined1 uStack_27;
  undefined4 uStack_24;
  undefined1 uStack_20;
  undefined1 uStack_1f;
  undefined4 uStack_1c;
  uint auStack_18 [3];
  
  bVar5 = 0;
  piVar1 = *(int **)(param_1 + 4);
  cVar2 = FUN_00404544(piVar1,PTR_PTR_0048344c);
  if (cVar2 == '\0') {
    return;
  }
  FUN_004859d4(piVar1);
  cVar2 = FUN_0043b9c8();
  if (cVar2 == '\0') {
    piVar3 = (int *)FUN_004859d4(piVar1);
    (**(code **)(*piVar3 + 0x6c))(piVar3,0);
  }
  auStack_1820[0x5f2] = 0;
  auStack_1820[0x5f4] = FUN_004859d4(piVar1);
  auStack_1820[0x5f3] = 0;
  auStack_1820[0x5f5] = *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x34);
  auStack_1820[0x5f6] = FUN_0056d940(*(int *)(param_1 + 0x1c));
  auStack_1820[0x5f0] = *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x4c);
  FUN_004f1bcc(param_1,&uStack_1c);
  auStack_1820[0x5f7] = uStack_1c;
  auStack_1820[(uint)bVar5 * -2 + 0x5f8] = auStack_18[(uint)bVar5 * -2];
  auStack_1820[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9] =
       auStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  (auStack_1820 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1] =
       (auStack_18 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  auStack_1820[0x5fb] = FUN_004859f8(piVar1);
  auStack_1820[0x5fb] = auStack_1820[0x5fb] & 0x7f;
  uStack_30 = (**(code **)(*piVar1 + 0x50))();
  uStack_2c = 0;
  uStack_28 = (undefined1)piVar1[0x5c];
  cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x1c),0);
  if (((cVar2 == '\0') || (iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)), iVar4 == 0)) ||
     (iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)),
     *(char *)(*(int *)(iVar4 + 0x80) + 6) == '\0')) {
    uStack_27 = 0;
  }
  else {
    uStack_27 = 1;
  }
  uStack_24 = FUN_004f1848(param_1);
  uStack_20 = DAT_004f1b64;
  uStack_1f = 0;
  FUN_004d1598(auStack_1820 + 0x5f0);
  return;
}

