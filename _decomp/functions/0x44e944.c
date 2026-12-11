// rea decompile_all
// name: FUN_0044e944
// address: 0x44e944
// body: available
// range: 0x44e944-0x44ea5e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044e944(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  undefined *puVar2;
  
  FUN_0045d970(param_1,param_2,param_3,param_3);
  FUN_0045d89c(param_1,param_2,s_LISTBOX_0044ea60);
  puVar2 = &DAT_00776ab4;
  if (*(char *)(param_1 + 0x23b) != '\0') {
    puVar2 = &DAT_00776abc;
  }
  *(uint *)(param_2 + 4) =
       *(uint *)(&DAT_00776ae4 + (uint)((byte)(*(byte *)(param_1 + 0x238) - 3) < 2) * 4) | 0x300001
       | *(uint *)(param_2 + 4) | *(uint *)(&DAT_00776a98 + (*(byte *)(param_1 + 0x238) & 0x7f) * 4)
       | *(uint *)(&DAT_00776aac + (uint)*(byte *)(param_1 + 0x23a) * 4) |
       *(uint *)(puVar2 + (uint)*(byte *)(param_1 + 0x208) * 4) |
       *(uint *)(&DAT_00776ac4 + (uint)*(byte *)(param_1 + 0x239) * 4) |
       *(uint *)(&DAT_00776acc + (uint)(*(int *)(param_1 + 0x22c) != 0) * 4) |
       *(uint *)(&DAT_00776998 + (uint)*(byte *)(param_1 + 0x224) * 4) |
       *(uint *)(&DAT_00776ad4 + (uint)(*(int *)(param_1 + 0x23c) != 0) * 4);
  if (((*PTR_DAT_00786cf4 != '\0') && (*(char *)(param_1 + 0x1a5) != '\0')) &&
     (*(char *)(param_1 + 0x224) == '\x01')) {
    *(uint *)(param_2 + 4) = *(uint *)(param_2 + 4) & 0xff7fffff;
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x200;
  }
  uVar1 = FUN_004045b4(param_1);
  *(uint *)(param_2 + 0x24) =
       *(uint *)(param_2 + 0x24) & ~(*(uint *)(&DAT_00776adc + (uVar1 & 0x7f) * 4) | 1);
  return;
}

