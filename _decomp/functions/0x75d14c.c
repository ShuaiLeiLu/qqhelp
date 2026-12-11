// rea decompile_all
// name: FUN_0075d14c
// address: 0x75d14c
// body: available
// range: 0x75d14c-0x75d1d3 inclusive
// range: 0x75d1de-0x75d22f inclusive
// range: 0x75d23a-0x75d243 inclusive
// range: 0x75d24e-0x75d25e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75d17f (push 0x75d244 followed by fs-segment stack chaining); handler 0x75d244 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75d18d (push 0x75d1d4 followed by fs-segment stack chaining); handler 0x75d1d4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75d1e9 (push 0x75d230 followed by fs-segment stack chaining); handler 0x75d230 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075d14c(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  if (*(int *)PTR_DAT_00786530 != 0) {
    return;
  }
  uStack_14 = (undefined1 *)0x75d16c;
  uVar2 = FUN_006be738(PTR_DAT_006bcf28,1);
  *(undefined4 *)PTR_DAT_00786530 = uVar2;
  puStack_18 = &LAB_0075d244;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_24 = &LAB_0075d1d4;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_DefaultGiftID_0075d264);
  if (extraout_EDX == 0) {
    if (iVar3 == 0) {
LAB_0075d1b2:
      iVar3 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
      (**(code **)(iVar3 + 0x38))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_DefaultGiftID_0075d264,iVar3,0xffffffff,
                 0xffffffff);
    }
  }
  else if (extraout_EDX < 1) goto LAB_0075d1b2;
  *in_FS_OFFSET = uStack_28;
  puStack_24 = &LAB_0075d230;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_DefaultGiftMCID_0075d284);
  if (extraout_EDX_00 == 0) {
    if (iVar3 != 0) goto LAB_0075d226;
  }
  else if (0 < extraout_EDX_00) goto LAB_0075d226;
  iVar3 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
  (**(code **)(iVar3 + 0x38))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_DefaultGiftMCID_0075d284,iVar3,0xffffffff,
             0xffffffff);
LAB_0075d226:
  puVar1 = uStack_14;
  *in_FS_OFFSET = uStack_28;
  *in_FS_OFFSET = uStack_1c;
  uStack_14 = (undefined1 *)0x75d25a;
  FUN_006c1080(*(undefined4 *)PTR_DAT_00786530,uStack_1c,puVar1);
  return;
}

