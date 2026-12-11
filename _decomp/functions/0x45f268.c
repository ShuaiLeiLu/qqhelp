// rea decompile_all
// name: FUN_0045f268
// address: 0x45f268
// body: available
// range: 0x45f268-0x45f346 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45f27d (push 0x45f347 followed by fs-segment stack chaining); handler 0x45f347 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045f268(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  HKL hkl;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_0045f347;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (PTR_DAT_00787768[0xc] != '\0') {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (*(int *)(param_1 + 0x188) != 0) {
      FUN_00478768(*(undefined4 *)PTR_DAT_007876e4,&local_8);
      iVar2 = FUN_0040ca18(*(undefined4 *)(param_1 + 0x188),local_8);
      puVar1 = puStack_18;
      if (iVar2 != 0) {
        piVar3 = (int *)FUN_00478568(*(undefined4 *)PTR_DAT_007876e4);
        iVar2 = (**(code **)(*piVar3 + 0x14))();
        puVar1 = puStack_18;
        if (iVar2 != 0) {
          hkl = *(HKL *)(*(int *)PTR_DAT_007876e4 + 0x3c);
          if (*(char *)(param_1 + 0x184) != '\0') {
            piVar3 = (int *)FUN_00478568(*(undefined4 *)PTR_DAT_007876e4);
            iVar2 = (**(code **)(*piVar3 + 0x54))(piVar3,*(undefined4 *)(param_1 + 0x188));
            if (-1 < iVar2) {
              piVar3 = (int *)FUN_00478568(*(undefined4 *)PTR_DAT_007876e4);
              hkl = (HKL)(**(code **)(*piVar3 + 0x18))(piVar3,iVar2);
            }
          }
          ActivateKeyboardLayout(hkl,1);
          puVar1 = puStack_18;
        }
      }
    }
    puStack_18 = puVar1;
    uVar4 = FUN_00460b1c(param_1);
    FUN_00465810(uVar4,*(undefined1 *)(param_1 + 0x184));
    puVar1 = puStack_18;
  }
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0045f34e;
  puStack_1c = (undefined1 *)0x45f346;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

