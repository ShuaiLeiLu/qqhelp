// rea decompile_all
// name: FUN_006f4574
// address: 0x6f4574
// body: available
// range: 0x6f4574-0x6f4730 inclusive
// range: 0x6f474c-0x6f4752 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f458a (push 0x6f4742 followed by fs-segment stack chaining); handler 0x6f4742 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f4598 (push 0x6f4731 followed by fs-segment stack chaining); handler 0x6f4731 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f4574(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_28 = local_8 + 4;
  puStack_34 = local_8 + 4;
  puStack_2c = &LAB_006f4742;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &LAB_006f4731;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  *(undefined4 *)(param_1 + 0xac) = 0;
  bVar1 = false;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0xc0));
  if (iVar2 == 0) {
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_30;
    return;
  }
  local_c = 0;
  local_14 = 0x30773b76;
  uStack_10 = 0x7fee42d1;
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    iVar4 = iVar2;
    do {
      FUN_006cee98(PTR_DAT_006cc754);
      if ((float10)*(double *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40) <= in_ST0) {
        if (((*(char *)(*(int *)(param_1 + 0xc0) + 0x20 + iVar3 * 0x40) == '\0') &&
            (*(char *)(*(int *)(param_1 + 0xc0) + 0x21 + iVar3 * 0x40) == '\0')) &&
           (*(char *)(*(int *)(param_1 + 0xc0) + 0x22 + iVar3 * 0x40) == '\0')) {
          bVar1 = true;
          local_c = iVar3;
          break;
        }
      }
      else if (*(double *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40) <
               (double)CONCAT44(uStack_10,local_14)) {
        bVar1 = true;
        local_14 = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40);
        uStack_10 = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x2c + iVar3 * 0x40);
        local_c = iVar3;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
    } while (iVar4 != 0);
  }
  if (!bVar1) {
    local_c = 0;
    local_14 = 0;
    uStack_10 = 0;
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      iVar4 = iVar2;
      do {
        if ((((double)CONCAT44(uStack_10,local_14) <
              *(double *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40)) &&
            ((double)_DAT_006f4754 < *(double *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40)))
           && (0 < *(int *)(*(int *)(param_1 + 0xc0) + 4 + iVar3 * 0x40))) {
          local_14 = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x28 + iVar3 * 0x40);
          uStack_10 = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x2c + iVar3 * 0x40);
          local_c = iVar3;
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  if (local_c == iVar2) {
    local_c = 0;
  }
  *(int *)(param_1 + 0xac) = *(int *)(param_1 + 0xc0) + local_c * 0x40;
  *in_FS_OFFSET = uStack_3c;
  return;
}

