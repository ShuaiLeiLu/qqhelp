// rea decompile_all
// name: FUN_0055f948
// address: 0x55f948
// body: available
// range: 0x55f948-0x55fad6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055f948(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      if (iVar3 != *(int *)(param_1 + 0x789c)) {
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_BORDERSMASK_0055fae0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x88 + iVar3 * 300) = uVar2;
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_OUTERMASK_0055faf4);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x124 + iVar3 * 300) = uVar2;
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_IMGTOPLEFT_0055fb08);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x8c + iVar3 * 300) = uVar2;
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_IMGTOPRIGHT_0055fb1c);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x90 + iVar3 * 300) = uVar2;
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_IMGBTMLEFT_0055fb30);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x94 + iVar3 * 300) = uVar2;
        uVar2 = FUN_00566f04(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_IMGBTMRIGHT_0055fb44);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x98 + iVar3 * 300) = uVar2;
        uVar2 = FUN_00567164(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_PATTERN_0055fb58);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x9c + iVar3 * 300) = uVar2;
        uVar2 = FUN_00567164(param_1,iVar3,
                             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                             s_PATTERN_0055fb58);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x34 + iVar3 * 300) = uVar2;
        if (1 < *(int *)(*(int *)(param_1 + 0x7894) + 8 + iVar3 * 300)) {
          uVar2 = FUN_00567164(param_1,iVar3,
                               *(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + iVar3 * 300),
                               s_HOTPATTERN_0055fb68);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x6c + iVar3 * 300) = uVar2;
        }
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

