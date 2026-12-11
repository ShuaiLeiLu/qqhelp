// rea decompile_all
// name: FUN_005c1688
// address: 0x5c1688
// body: available
// range: 0x5c1688-0x5c1826 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c1688(int param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  byte local_14;
  byte local_13;
  byte local_12;
  
  iVar1 = FUN_00406858(param_2);
  FUN_00406a34(param_3,PTR_DAT_005952f4,1,(iVar1 + 2) / 3 << 2);
  iVar4 = 0;
  iVar2 = 0;
  if (0 < iVar1) {
    do {
      if (iVar1 - iVar2 < 3) {
        if (iVar1 - iVar2 < 2) {
          local_14 = *(byte *)(param_2 + iVar2);
          local_13 = 0;
          local_12 = 0;
          uVar3 = 1;
        }
        else {
          local_14 = *(byte *)(param_2 + iVar2);
          local_13 = *(byte *)(param_2 + 1 + iVar2);
          local_12 = 0;
          uVar3 = 2;
        }
      }
      else {
        local_14 = *(byte *)(param_2 + iVar2);
        local_13 = *(byte *)(param_2 + 1 + iVar2);
        local_12 = *(byte *)(param_2 + 2 + iVar2);
        uVar3 = 3;
      }
      iVar2 = iVar2 + uVar3;
      *(undefined1 *)(*param_3 + iVar4) =
           *(undefined1 *)(*(int *)(param_1 + 0x30) + (uint)(local_14 >> 2));
      *(undefined1 *)(*param_3 + 1 + iVar4) =
           *(undefined1 *)
            (*(int *)(param_1 + 0x30) + ((uint)(local_14 & 3) << 4 | (uint)(local_13 >> 4)));
      *(undefined1 *)(*param_3 + 2 + iVar4) =
           *(undefined1 *)
            (*(int *)(param_1 + 0x30) + ((uint)(local_13 & 0xf) << 2 | (uint)(local_12 >> 6)));
      *(undefined1 *)(*param_3 + 3 + iVar4) =
           *(undefined1 *)(*(int *)(param_1 + 0x30) + (uint)(local_12 & 0x3f));
      iVar4 = iVar4 + 4;
      if ((uVar3 < 3) &&
         (*(undefined1 *)(*param_3 + -1 + iVar4) = *(undefined1 *)(param_1 + 0x34), uVar3 == 1)) {
        *(undefined1 *)(*param_3 + -2 + iVar4) = *(undefined1 *)(param_1 + 0x34);
      }
    } while (iVar2 < iVar1);
  }
  FUN_00406a34(param_3,PTR_DAT_005952f4,1,iVar4);
  return;
}

