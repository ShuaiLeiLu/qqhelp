// rea decompile_all
// name: FUN_004da678
// address: 0x4da678
// body: available
// range: 0x4da678-0x4da777 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004da678(undefined4 param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_28 = *param_2;
  local_24 = param_2[1];
  local_20 = param_2[2];
  local_1c = param_2[3];
  local_c = param_3;
  local_8 = param_1;
  iVar1 = FUN_004d7ad8(param_1,0,0);
  uVar2 = FUN_0055aa68(&local_28,0);
  local_10 = uVar2 + iVar1 * -2;
  if ((local_c < local_28) || (local_20 <= local_c)) {
    uVar3 = 0xffffffff;
  }
  else {
    FUN_004d7ef8(local_8,&local_28,&local_14,&local_18);
    if ((int)uVar2 <= iVar1 * 2) {
      iVar1 = (int)uVar2 >> 1;
      if (iVar1 < 0) {
        iVar1 = iVar1 + (uint)((uVar2 & 1) != 0);
      }
    }
    if ((param_4 < local_24) || (local_24 + iVar1 <= param_4)) {
      if ((param_4 < local_1c - iVar1) || (local_1c <= param_4)) {
        if (local_14 < local_10) {
          if ((param_4 < local_18) || (local_18 + local_14 <= param_4)) {
            if ((param_4 < local_24 + iVar1) || (local_18 <= param_4)) {
              if ((param_4 < local_18 + local_14) || (local_1c - iVar1 <= param_4)) {
                uVar3 = 0xffffffff;
              }
              else {
                uVar3 = 3;
              }
            }
            else {
              uVar3 = 2;
            }
          }
          else {
            uVar3 = 5;
          }
        }
        else {
          uVar3 = 0xffffffff;
        }
      }
      else {
        uVar3 = 1;
      }
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}

