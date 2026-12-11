// rea decompile_all
// name: FUN_0050a9d8
// address: 0x50a9d8
// body: available
// range: 0x50a9d8-0x50ab3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050a9d8(int param_1,int param_2)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined1 local_34 [12];
  undefined1 local_28 [4];
  undefined1 local_24 [24];
  
  if (((((*(byte *)(param_1 + 0x1c) & 8) != 0) || (*(int *)(param_1 + 0x20c) == 0)) ||
      ((*(byte *)(*(int *)(param_1 + 0x20c) + 0x1c) & 8) != 0)) ||
     ((cVar2 = FUN_0056e41c(*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x288),0), cVar2 == '\0' ||
      (*(char *)(param_1 + 0x1a6) == '\0')))) {
    FUN_0045ef38(param_1,param_2);
    return;
  }
  uVar3 = FUN_0056d954(*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x288));
  *(undefined1 *)(*(int *)(*(int *)(param_1 + 0x20c) + 0x288) + 0x28) = uVar3;
  if (*(int *)(param_2 + 4) == 0) {
    return;
  }
  iVar1 = *(int *)(*(int *)(param_1 + 0x20c) + 0x288);
  if (((*(ushort *)(iVar1 + 0x56) & 0x200) == 0x200) &&
     (*(int *)(param_2 + 4) != *(int *)(iVar1 + 0x5c))) {
    return;
  }
  iVar1 = *(int *)(*(int *)(param_1 + 0x20c) + 0x288);
  if (*(char *)(iVar1 + 0x28) == '\0') {
    if (*(char *)(iVar1 + 0x80) != '\0') {
      FUN_0050a0f8(*(int *)(param_1 + 0x20c));
    }
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),local_34,*(undefined4 *)(param_1 + 0x4c));
    puVar8 = local_34;
    uVar7 = *(undefined4 *)(param_2 + 4);
    uVar6 = 0;
    uVar5 = 0;
    uVar4 = 0;
    FUN_00407b64(*(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x16c),
                 *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x16c),0,local_24,0);
    FUN_0056fc60(param_1,*(undefined4 *)(*(int *)(param_1 + 0x20c) + 0x288),local_24,uVar4,uVar5,
                 uVar6,uVar7,puVar8);
    FUN_00407b80(0,0,local_28);
    FUN_0051c1a0(*(undefined4 *)(param_2 + 4),param_1,1,1,0,local_28);
    FUN_0051bf58(param_1);
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

