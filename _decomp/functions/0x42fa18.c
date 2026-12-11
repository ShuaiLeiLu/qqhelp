// rea decompile_all
// name: FUN_0042fa18
// address: 0x42fa18
// body: available
// range: 0x42fa18-0x42fb5e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42fa43 (push 0x42fb5f followed by fs-segment stack chaining); handler 0x42fb5f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042fa18(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = *(undefined4 *)(param_1 + 0x20);
  local_14 = *(undefined4 *)(param_1 + 0x28);
  puStack_28 = &LAB_0042fb5f;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  *(ushort *)(param_2 + 7) = *(ushort *)(param_2 + 7) | 4;
  local_c = param_2;
  local_8 = param_1;
  iVar2 = FUN_004328ec(param_2);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_004328c0(local_c,iVar5);
      if ((*(byte *)(iVar3 + 0x24) & 4) != 0) {
        iVar3 = FUN_004328c0(local_c,iVar5);
        *(ushort *)(iVar3 + 0x1c) = *(ushort *)(iVar3 + 0x1c) | 4;
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (*(int *)(local_8 + 0x30) != 0) {
    uVar4 = FUN_0042f9c8(local_c[2]);
    *(undefined4 *)(local_8 + 0x20) = uVar4;
  }
  if (*(short *)(local_8 + 0x42) != 0) {
    if (*(int *)(local_8 + 0x20) != 0) {
      cVar1 = FUN_00404544(*(int *)(local_8 + 0x20),PTR_PTR_0042712c);
      if (cVar1 == '\0') goto LAB_0042faf7;
    }
    local_18 = *(undefined4 *)(local_8 + 0x20);
    (**(code **)(local_8 + 0x40))
              (*(undefined4 *)(local_8 + 0x44),local_8,local_c,local_8 + 0x28,&local_18,local_c[2]);
    *(undefined4 *)(local_8 + 0x20) = local_18;
  }
LAB_0042faf7:
  (**(code **)(*local_c + 0x24))(local_c,local_8);
  *(ushort *)(local_c + 7) = *(ushort *)(local_c + 7) & 0xfffb;
  iVar2 = FUN_004328ec(local_c);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_004328c0(local_c,iVar5);
      if ((*(byte *)(iVar3 + 0x24) & 4) != 0) {
        iVar3 = FUN_004328c0(local_c,iVar5);
        *(ushort *)(iVar3 + 0x1c) = *(ushort *)(iVar3 + 0x1c) & 0xfffb;
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  *(undefined4 *)(local_8 + 0x20) = local_10;
  *(undefined4 *)(local_8 + 0x28) = local_14;
  return;
}

