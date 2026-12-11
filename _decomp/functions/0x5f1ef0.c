// rea decompile_all
// name: FUN_005f1ef0
// address: 0x5f1ef0
// body: available
// range: 0x5f1ef0-0x5f1fe6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f1ef0(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  ushort *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  ushort local_2c;
  int local_28;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  iVar1 = *(int *)(param_1 + 0x1bc);
  uVar2 = *(undefined4 *)(param_1 + 0x19c);
  if (((*(int *)(param_1 + 0x114) != 0) && (*(int *)(iVar1 + 0x28) == 0)) &&
     (iVar5 = FUN_005f19b4(param_1), iVar5 == 0)) {
    return 0;
  }
  local_20 = **(undefined4 **)(param_1 + 0x18);
  local_1c = (*(undefined4 **)(param_1 + 0x18))[1];
  iVar5 = *(int *)(iVar1 + 0xc);
  iVar6 = *(int *)(iVar1 + 0x10);
  local_28 = 0;
  local_10 = param_1;
  do {
    if (*(int *)(param_1 + 0x164) <= local_28) {
      puVar4 = *(undefined4 **)(param_1 + 0x18);
      *puVar4 = local_20;
      puVar4[1] = local_1c;
      *(int *)(iVar1 + 0xc) = iVar5;
      *(int *)(iVar1 + 0x10) = iVar6;
      *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
      return 1;
    }
    puVar3 = (ushort *)*param_2;
    if (iVar6 < 1) {
      iVar5 = FUN_005f28bc(&local_20,iVar5,iVar6,1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar6 = local_14;
      iVar5 = local_18;
    }
    iVar6 = iVar6 + -1;
    if ((iVar5 >> ((byte)iVar6 & 0x1f) & 1U) != 0) {
      local_2c = (ushort)(1 << ((byte)uVar2 & 0x1f));
      *puVar3 = *puVar3 | local_2c;
    }
    local_28 = local_28 + 1;
    param_2 = param_2 + 1;
  } while( true );
}

