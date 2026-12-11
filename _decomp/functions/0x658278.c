// rea decompile_all
// name: FUN_00658278
// address: 0x658278
// body: available
// range: 0x658278-0x6583bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00658278(int param_1)

{
  int iVar1;
  bool bVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined1 auStack_48 [36];
  undefined1 local_24 [8];
  undefined1 local_1c [16];
  
  if ((*(char *)(*(int *)(param_1 + 0x238) + 0x80) == '\0') &&
     (*(char *)(*(int *)(param_1 + 0x238) + 0x40) == '\0')) {
    cVar3 = FUN_0051ca70(*(undefined4 *)(param_1 + 0x30),0xb);
    if (cVar3 != '\0') goto LAB_006582ae;
    bVar2 = false;
  }
  else {
LAB_006582ae:
    bVar2 = true;
  }
  FUN_00407b80(*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x44),local_24);
  puVar6 = local_24;
  (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),local_1c);
  uVar4 = FUN_00407b88(local_1c,puVar6);
  if ((char)uVar4 != '\0') {
    FUN_00407b80(*(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x48),
                 *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x4c),local_24);
    puVar6 = local_24;
    (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),local_1c);
    uVar4 = FUN_00407b88(local_1c,puVar6);
    if ((char)uVar4 != '\0') {
      iVar5 = 0;
      goto LAB_0065831a;
    }
  }
  iVar5 = CONCAT31((int3)((uint)uVar4 >> 8),1);
LAB_0065831a:
  iVar1 = *(int *)(param_1 + 0x238);
  *(char *)(iVar1 + 0x40) = (char)iVar5;
  if (bVar2) {
    FUN_0056cd04(iVar1,auStack_48);
    FUN_0056cbe8(*(undefined4 *)(param_1 + 0x238));
    uVar4 = 0;
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),local_1c,*(undefined4 *)(param_1 + 0x4c));
    puVar6 = local_1c;
    FUN_00407b80(*(undefined4 *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x44),local_24,puVar6,
                 uVar4);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x238),auStack_48,0,0,0,0,
                 *(undefined4 *)(*(int *)(param_1 + 0x238) + 0x4c),local_24,puVar6,uVar4);
    FUN_0065811c(param_1);
    if (*(char *)(param_1 + 0x215) != '\0') {
      FUN_00658024(param_1);
    }
    iVar5 = *(int *)(param_1 + 0x238);
    *(undefined1 *)(iVar5 + 0x80) = 0;
  }
  return CONCAT31((int3)((uint)iVar5 >> 8),1);
}

