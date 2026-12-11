// rea decompile_all
// name: FUN_004adf24
// address: 0x4adf24
// body: available
// range: 0x4adf24-0x4ae065 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4adf4c (push 0x4ae066 followed by fs-segment stack chaining); handler 0x4ae066 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004adf24(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  DWORD DVar3;
  uint uVar4;
  DWORD DVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_10;
  undefined1 local_c [8];
  
  puStack_1c = (undefined1 *)0x4adf34;
  DVar3 = GetTickCount();
  puStack_1c = (undefined1 *)0x4adf41;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 0x24));
  puStack_20 = &LAB_004ae066;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = local_c + 8;
  if (*(int *)(param_1 + 8) != 0) {
    uVar4 = *(int *)(param_1 + 0x18) * 1000;
    if ((int)uVar4 < 0) {
      puStack_1c = local_c + 8;
      if (0 < (int)uVar4 >> 0x1f) goto LAB_004ae04d;
    }
    else {
      puStack_1c = local_c + 8;
      if (DVar3 - *(int *)(*(int *)(param_1 + 8) + 8) < uVar4) goto LAB_004ae04d;
    }
    local_10 = *(int *)(param_1 + 4);
    puStack_1c = local_c + 8;
    while (((local_10 != 0 && (*(int *)(param_1 + 0x14) < *(int *)(param_1 + 0x1c))) &&
           (DVar5 = GetTickCount(), DVar5 - DVar3 < 0x19))) {
      if (*(int *)(param_1 + 8) == *(int *)(local_10 + 4)) {
        piVar1 = *(int **)(param_1 + 8);
        *(undefined4 *)(local_10 + 4) = 0;
        *(int *)(param_1 + 8) = local_10;
        if (*piVar1 != 0) {
          if (*(int *)(param_1 + 0x28) == 0) {
            if (*(short *)(param_1 + 0x3a) == 0) {
              FUN_004043ac(*piVar1);
            }
            else {
              (**(code **)(param_1 + 0x38))(*(undefined4 *)(param_1 + 0x3c),*piVar1);
            }
          }
          else {
            FUN_00404568(*piVar1,*(undefined4 *)(param_1 + 0x28));
            FUN_004043ac();
          }
        }
        FUN_00402f10(piVar1,0xc);
        *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -1;
        *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -1;
      }
      else {
        local_10 = *(int *)(local_10 + 4);
      }
    }
  }
LAB_004ae04d:
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004ae06d;
  puStack_20 = (undefined1 *)0x4ae065;
  FUN_004ae1e8(*(undefined4 *)(param_1 + 0x24),uStack_24,puVar2);
  return;
}

