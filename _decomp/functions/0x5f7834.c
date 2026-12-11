// rea decompile_all
// name: FUN_005f7834
// address: 0x5f7834
// body: available
// range: 0x5f7834-0x5f7930 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f7834(int param_1,int *param_2,int *param_3,int param_4,int *param_5,int param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *local_20;
  undefined4 *local_1c;
  uint local_18;
  int local_14;
  int local_10;
  
  iVar2 = *(int *)(param_1 + 0x1c4);
  if (*(int *)(param_1 + 0x138) <= *(int *)(iVar2 + 0x5c)) {
    local_10 = 0;
    local_14 = *(int *)(param_1 + 0xd8);
    local_1c = (undefined4 *)(iVar2 + 0x34);
    local_20 = param_2;
    for (; local_10 < *(int *)(param_1 + 0x24); local_10 = local_10 + 1) {
      (*(code *)*local_1c)
                (param_1,local_14,*param_3 * local_1c[0xc] * 4 + *local_20,
                 local_10 * 4 + iVar2 + 0xc);
      local_1c = local_1c + 1;
      local_20 = local_20 + 1;
      local_14 = local_14 + 0x54;
    }
    *(undefined4 *)(iVar2 + 0x5c) = 0;
  }
  local_18 = *(int *)(param_1 + 0x138) - *(int *)(iVar2 + 0x5c);
  if (*(uint *)(iVar2 + 0x60) < local_18) {
    local_18 = *(uint *)(iVar2 + 0x60);
  }
  uVar1 = param_4 - *param_5;
  if (uVar1 < local_18) {
    local_18 = uVar1;
  }
  (**(code **)(*(int *)(param_1 + 0x1c8) + 4))
            (param_1,iVar2 + 0xc,*(int *)(iVar2 + 0x5c),local_18,*param_5 * 4 + param_6);
  *param_5 = *param_5 + local_18;
  *(int *)(iVar2 + 0x60) = *(int *)(iVar2 + 0x60) - local_18;
  iVar3 = *(int *)(iVar2 + 0x5c) + local_18;
  *(int *)(iVar2 + 0x5c) = iVar3;
  if (*(int *)(param_1 + 0x138) <= iVar3) {
    *param_3 = *param_3 + 1;
  }
  return;
}

