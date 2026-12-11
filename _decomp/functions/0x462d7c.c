// rea decompile_all
// name: FUN_00462d7c
// address: 0x462d7c
// body: available
// range: 0x462d7c-0x462ef1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00462d7c(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined1 local_18 [16];
  int local_8;
  
  iVar2 = *(int *)(param_1 + 4);
  if (iVar2 == 0) {
    return;
  }
  if (*(char *)(iVar2 + 0x57) == '\0') {
    return;
  }
  if (*(int *)(*(int *)(param_1 + 0x1c) + 0x6c) != 0) {
    return;
  }
  *(undefined1 *)(iVar2 + 0x9c) = *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x10);
  local_8 = param_1;
  iVar2 = FUN_00462b24(param_1,2);
  iVar3 = FUN_00462b24(local_8,1);
  cVar1 = FUN_00462d4c();
  if (cVar1 != '\0') {
    if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) == '\x01') {
      iVar2 = iVar2 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
    }
    else {
      iVar3 = iVar3 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
    }
  }
  iVar4 = FUN_00462fd0(local_8);
  if ((iVar4 == 0) &&
     (((*(int *)(local_8 + 0x14) == *(int *)(*(int *)(local_8 + 0x1c) + 100) ||
       (*(char *)(*(int *)(local_8 + 0x14) + 0x10) !=
        *(char *)(*(int *)(*(int *)(local_8 + 0x1c) + 100) + 0x10))) ||
      (iVar4 = FUN_00462ef4(local_8), *(int *)(*(int *)(local_8 + 0x1c) + 0x68) <= iVar4)))) {
    if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) ==
        *(char *)(*(int *)(*(int *)(local_8 + 0x1c) + 100) + 0x10)) goto LAB_00462ea2;
    iVar4 = FUN_00462ef4(local_8);
    iVar5 = FUN_00462ef4(*(undefined4 *)(*(int *)(local_8 + 0x1c) + 100));
    if (iVar5 <= iVar4) goto LAB_00462ea2;
  }
  if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) == '\x01') {
    iVar3 = iVar3 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
  }
  else {
    iVar2 = iVar2 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
  }
LAB_00462ea2:
  puVar8 = local_18;
  uVar6 = FUN_00462aa0(local_8,1);
  uVar7 = FUN_00462aa0(local_8,2);
  FUN_00427454(uVar7,uVar6,iVar2,puVar8,iVar3);
  (**(code **)**(undefined4 **)(local_8 + 0x1c))
            (*(undefined4 **)(local_8 + 0x1c),*(undefined4 *)(local_8 + 4),local_18);
  FUN_00459b70(*(undefined4 *)(local_8 + 4),local_18);
  return;
}

