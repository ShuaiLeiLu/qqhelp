// rea decompile_all
// name: FUN_00605364
// address: 0x605364
// body: available
// range: 0x605364-0x6054a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00605364(uint param_1,undefined4 param_2,int param_3,int param_4,undefined4 param_5,
                undefined4 param_6,undefined4 param_7,int *param_8,int *param_9)

{
  int iVar1;
  int iVar2;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  uint local_8;
  
  local_14 = 0;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = (**(code **)(param_4 + 0x20))(*(undefined4 *)(param_4 + 0x28),0x120,4);
  if (iVar1 == 0) {
    iVar2 = -4;
  }
  else {
    iVar2 = FUN_00604dd4(local_10,local_8,0x101,iVar1,&local_14,param_5,param_9,param_7,
                         &DAT_00783ed8,&DAT_00783e5c);
    if ((iVar2 == 0) && (*param_9 != 0)) {
      iVar2 = FUN_00604dd4(local_8 * 4 + local_10,local_c,0,iVar1,&local_14,param_5,param_8,param_6,
                           &DAT_00783fcc,&DAT_00783f54);
      if ((iVar2 == 0) && ((*param_8 != 0 || (local_8 < 0x102)))) {
        (**(code **)(param_4 + 0x24))(*(undefined4 *)(param_4 + 0x28),iVar1);
        iVar2 = 0;
      }
      else {
        if (iVar2 == -3) {
          *(char **)(param_4 + 0x18) = s_oversubscribed_distance_tree_00785209;
        }
        else if (iVar2 == -5) {
          *(char **)(param_4 + 0x18) = s_incomplete_distance_tree_00785226;
          iVar2 = -3;
        }
        else if (iVar2 != -4) {
          *(char **)(param_4 + 0x18) = s_empty_distance_tree_with_lengths_0078523f;
          iVar2 = -3;
        }
        (**(code **)(param_4 + 0x24))(*(undefined4 *)(param_4 + 0x28),iVar1);
      }
    }
    else {
      if (iVar2 == -3) {
        *(char **)(param_4 + 0x18) = s_oversubscribed_literal_length_tr_007851c7;
      }
      else if (iVar2 != -4) {
        *(char **)(param_4 + 0x18) = s_incomplete_literal_length_tree_007851ea;
        iVar2 = -3;
      }
      (**(code **)(param_4 + 0x24))(*(undefined4 *)(param_4 + 0x28),iVar1);
    }
  }
  return iVar2;
}

