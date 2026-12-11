// rea decompile_all
// name: FUN_006c3144
// address: 0x6c3144
// body: available
// range: 0x6c3144-0x6c31b8 inclusive
// range: 0x6c31c3-0x6c3950 inclusive
// range: 0x6c395b-0x6c396d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c317a (push 0x6c31b9 followed by fs-segment stack chaining); handler 0x6c31b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c31ce (push 0x6c3951 followed by fs-segment stack chaining); handler 0x6c3951 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006c3144(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_30 [8];
  undefined4 uStack_28;
  int local_10;
  int local_c;
  
  uStack_28 = 0x6c315b;
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 4));
  if (-1 < local_10 + -1) {
    local_c = 0;
    do {
      uVar1 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStack_30;
      iVar2 = *(int *)(*(int *)(param_1 + 4) + local_c * 4);
      if (*(char *)(iVar2 + 0x7d) != '\0') {
        if (*(int *)(param_1 + 0xc) == 0) {
          *(int *)(param_1 + 0xc) = iVar2;
        }
        else if (*(int *)(iVar2 + 0x6c) < *(int *)(*(int *)(param_1 + 0xc) + 0x6c)) {
          *(int *)(param_1 + 0xc) = iVar2;
        }
      }
      *in_FS_OFFSET = uVar1;
      uVar1 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStack_30;
      iVar2 = *(int *)(*(int *)(param_1 + 4) + local_c * 4);
      iVar3 = *(int *)(iVar2 + 0x58);
      if (iVar3 < 2) {
        *(double *)(iVar2 + 0x88) =
             (double)((float)(iVar3 * *(int *)(iVar2 + 0x5c) * *(int *)(iVar2 + 0x50) -
                             *(int *)(iVar2 + 0x28)) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0x98) =
             (double)((float)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x60) + 5) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0x90) =
             (double)((float)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x5c) *
                             *(int *)(iVar2 + 0x50)) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0xa0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3974 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((float10)*(int *)(iVar2 + 0x74) / (float10)_DAT_006c3970));
        *(undefined4 *)(iVar2 + 0xb0) = *(undefined4 *)(iVar2 + 0x98);
        *(undefined4 *)(iVar2 + 0xb4) = *(undefined4 *)(iVar2 + 0x9c);
        *(double *)(iVar2 + 0xa8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3974 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((float10)*(int *)(iVar2 + 0x74) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xb8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3980 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 200) =
             (double)((float10)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x60) + 5) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xc0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3980 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xd0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xe0) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xd8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xe8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xf8) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xf0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58)) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x100) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x110) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x108) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x118) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x128) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39d0 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x120) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
      }
      else {
        *(double *)(iVar2 + 0x88) =
             (double)((float)(iVar3 * *(int *)(iVar2 + 0x5c) * *(int *)(iVar2 + 0x50) -
                             *(int *)(iVar2 + 0x28)) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0x98) =
             (double)((float)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x60) + 5) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0x90) =
             (double)((float)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x5c) *
                             *(int *)(iVar2 + 0x50)) /
                     ((float)*(int *)(iVar2 + 0x74) / _DAT_006c3970));
        *(double *)(iVar2 + 0xa0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3974 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((float10)*(int *)(iVar2 + 0x74) / (float10)_DAT_006c3970));
        *(undefined4 *)(iVar2 + 0xb0) = *(undefined4 *)(iVar2 + 0x98);
        *(undefined4 *)(iVar2 + 0xb4) = *(undefined4 *)(iVar2 + 0x9c);
        *(double *)(iVar2 + 0xa8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3974 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((float10)*(int *)(iVar2 + 0x74) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xb8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3980 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 200) =
             (double)((float10)(*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x60) + 5) /
                     ((_DAT_006c398c *
                      (float10)((*(int *)(iVar2 + 0x58) + -1) * *(int *)(iVar2 + 0x70) +
                               *(int *)(iVar2 + 0x6c))) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xc0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3980 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xd0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xe0) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xd8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c3998 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c398c * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xe8) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xf8) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0xf0) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39a8 * (float10)*(int *)(iVar2 + 0x58)) /
                     (((float10)*(int *)(iVar2 + 0x74) * (float10)_DAT_006c39b4) /
                     (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x100) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x110) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x108) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x118) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                       (float10)*(int *)(iVar2 + 0x5c) *
                       _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58) -
                      (float10)*(int *)(iVar2 + 0x28)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x128) =
             (double)(((float10)*(int *)(iVar2 + 0x60) *
                       _DAT_006c39d0 * (float10)*(int *)(iVar2 + 0x58) + (float10)_DAT_006c39a4) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
        *(double *)(iVar2 + 0x120) =
             (double)(((float10)*(int *)(iVar2 + 0x50) *
                      (float10)*(int *)(iVar2 + 0x5c) *
                      _DAT_006c39b8 * (float10)*(int *)(iVar2 + 0x58)) /
                     ((_DAT_006c39c4 * (float10)*(int *)(iVar2 + 0x74)) / (float10)_DAT_006c3970));
      }
      *in_FS_OFFSET = uVar1;
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  return;
}

