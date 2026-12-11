// rea decompile_all
// name: FUN_006aa7fc
// address: 0x6aa7fc
// body: available
// range: 0x6aa7fc-0x6aa9e6 inclusive
// range: 0x6aa9f1-0x6aa9fa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa81d (push 0x6aa9e7 followed by fs-segment stack chaining); handler 0x6aa9e7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_006aa7fc(void)

{
  double dVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar8;
  int in_stack_00000004;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 uStack_18;
  int local_10;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  piVar6 = (int *)(in_stack_00000004 + -4);
  local_8 = 0xffffffff;
  puStack_30 = &LAB_006aa9e7;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar3 = FUN_00406858(*(undefined4 *)(*piVar6 + 0x68));
  if (iVar3 == 0) {
    *in_FS_OFFSET = uStack_34;
  }
  else {
    local_10 = 0;
    local_1c = 0;
    uStack_18 = 0;
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      bVar7 = true;
      iVar5 = iVar3;
      do {
        FUN_004056e8(*(undefined4 *)(*(int *)PTR_DAT_00786710 + 0x834),&DAT_006aaa04);
        if (bVar7) {
          if (**(int **)(*(int *)(*piVar6 + 0x68) + 4 + iVar4 * 0x48) == 0x410) {
            bVar2 = *(byte *)(*(int *)(*piVar6 + 0x68) + iVar4 * 0x48);
            *in_FS_OFFSET = uStack_34;
            return (uint)bVar2;
          }
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          fVar8 = in_ST7;
          if (((in_ST0 < (float10)*(double *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48)) &&
              (dVar1 = *(double *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48),
              bVar7 = dVar1 == (double)CONCAT44(uStack_18,local_1c),
              (double)CONCAT44(uStack_18,local_1c) < dVar1)) &&
             (FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*piVar6 + 0x68) + 4 + iVar4 * 0x48) + 0x2c),
                           &DAT_006aaa04), bVar7)) {
            local_1c = *(undefined4 *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48);
            uStack_18 = *(undefined4 *)(*(int *)(*piVar6 + 0x68) + 0x24 + iVar4 * 0x48);
            local_10 = iVar4;
          }
        }
        else {
          if (**(int **)(*(int *)(*piVar6 + 0x68) + 4 + iVar4 * 0x48) == 0x5dd) {
            bVar2 = *(byte *)(*(int *)(*piVar6 + 0x68) + iVar4 * 0x48);
            *in_FS_OFFSET = uStack_34;
            return (uint)bVar2;
          }
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          fVar8 = in_ST7;
          if (((in_ST0 < (float10)*(double *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48)) &&
              (dVar1 = *(double *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48),
              bVar7 = dVar1 == (double)CONCAT44(uStack_18,local_1c),
              (double)CONCAT44(uStack_18,local_1c) < dVar1)) &&
             (FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(*piVar6 + 0x68) + 4 + iVar4 * 0x48) + 0x2c),
                           &DAT_006aaa10), bVar7)) {
            local_1c = *(undefined4 *)(*(int *)(*piVar6 + 0x68) + 0x20 + iVar4 * 0x48);
            uStack_18 = *(undefined4 *)(*(int *)(*piVar6 + 0x68) + 0x24 + iVar4 * 0x48);
            local_10 = iVar4;
          }
        }
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + -1;
        bVar7 = iVar5 == 0;
        in_ST0 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar8;
      } while (!bVar7);
    }
    if (local_10 == iVar3) {
      local_10 = 0;
    }
    local_8 = (uint)*(byte *)(*(int *)(*piVar6 + 0x68) + local_10 * 0x48);
    *in_FS_OFFSET = uStack_34;
  }
  return local_8;
}

