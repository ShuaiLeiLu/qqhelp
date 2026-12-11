// rea decompile_all
// name: FUN_006a1954
// address: 0x6a1954
// body: available
// range: 0x6a1954-0x6a1ad3 inclusive
// range: 0x6a1ade-0x6a1ae7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a1976 (push 0x6a1ad4 followed by fs-segment stack chaining); handler 0x6a1ad4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_006a1954(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined1 local_8 [4];
  
  puVar3 = PTR_DAT_007871f4;
  puStack_24 = local_8 + 4;
  local_c = 0;
  puStack_28 = &LAB_006a1ad4;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_14 = 0;
  uStack_10 = 0;
  iVar4 = FUN_00406858(*(undefined4 *)(*(int *)puVar3 + 4));
  if (-1 < iVar4 + -1) {
    uVar6 = 0;
    do {
      if (((*(char *)(*(int *)(*(int *)puVar3 + 4) + 0x4a + uVar6 * 0x90) == '\0') ||
          (*PTR_DAT_00787470 != '\0')) &&
         ((*(int *)(*(int *)(*(int *)puVar3 + 4) + 0x50 + uVar6 * 0x90) < 1 ||
          (*(char *)(*(int *)(*(int *)puVar3 + 4) + 0x49 + uVar6 * 0x90) != '\0')))) {
        uVar1 = *(uint *)(*(int *)(*(int *)puVar3 + 4) + 0x18 + uVar6 * 0x90);
        iVar5 = (int)uVar1 >> 0x1f;
        iVar2 = *(int *)(*(int *)(param_4 + -4) + 0x3c);
        if (iVar2 == iVar5) {
          if (uVar1 <= *(uint *)(*(int *)(param_4 + -4) + 0x38)) {
LAB_006a1a0f:
            if (((*(char *)(*(int *)(*(int *)puVar3 + 4) + 0x88 + uVar6 * 0x90) == '\0') &&
                (*(char *)(*(int *)(*(int *)puVar3 + 4) + 0x49 + uVar6 * 0x90) != '\0')) &&
               ((double)CONCAT44(uStack_10,local_14) <
                *(double *)(*(int *)(*(int *)puVar3 + 4) + 0x58 + uVar6 * 0x90))) {
              bVar7 = (uVar6 & 0x7fffffff) == 0;
              FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)puVar3 + 4) + 0x2c + uVar6 * 0x90),
                           param_1);
              if (bVar7) {
                uVar1 = *(uint *)(*(int *)(*(int *)puVar3 + 4) + 0x10 + uVar6 * 0x90);
                iVar5 = (int)uVar1 >> 0x1f;
                iVar2 = *(int *)(*(int *)(param_4 + -4) + 0x5c);
                if (iVar2 == iVar5) {
                  if (uVar1 <= *(uint *)(*(int *)(param_4 + -4) + 0x58)) {
LAB_006a1a96:
                    local_14 = *(undefined4 *)(*(int *)(*(int *)puVar3 + 4) + 0x58 + uVar6 * 0x90);
                    uStack_10 = *(undefined4 *)(*(int *)(*(int *)puVar3 + 4) + 0x5c + uVar6 * 0x90);
                    local_c = *(undefined4 *)(*(int *)(*(int *)puVar3 + 4) + uVar6 * 0x90);
                  }
                }
                else if (iVar5 <= iVar2) goto LAB_006a1a96;
              }
            }
          }
        }
        else if (iVar5 <= iVar2) goto LAB_006a1a0f;
      }
      uVar6 = uVar6 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  return local_c;
}

