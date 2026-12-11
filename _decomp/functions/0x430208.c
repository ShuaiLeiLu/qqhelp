// rea decompile_all
// name: FUN_00430208
// address: 0x430208
// body: available
// range: 0x430208-0x4302ba inclusive
// range: 0x4302c2-0x4302d2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43024f (push 0x4302bb followed by fs-segment stack chaining); handler 0x4302bb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00430208(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  
  puStack_24 = (undefined1 *)0x430220;
  FUN_004045f8(*param_2);
  puStack_24 = (undefined1 *)0x430225;
  iVar4 = FUN_004244f4();
  iVar4 = (int)*(short *)(iVar4 + 8);
  if (iVar4 < 1) {
    puStack_24 = (undefined1 *)0x4302cd;
    (**(code **)(*param_2 + 4))(param_2,param_1);
    return;
  }
  puStack_24 = (undefined1 *)0x430241;
  iVar5 = FUN_00402ee0(iVar4 << 2);
  puStack_28 = &LAB_004302bb;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  uVar6 = FUN_004045f8(*param_2);
  FUN_00424768(uVar6,iVar5);
  if (-1 < iVar4 + -1) {
    iVar8 = 0;
    iVar7 = iVar4;
    do {
      iVar1 = *(int *)(iVar5 + iVar8 * 4);
      if (iVar1 == 0) break;
      cVar3 = FUN_004247bc(param_2,iVar1);
      if (cVar3 != '\0') {
        FUN_004312b4(param_1,param_2,iVar1);
      }
      iVar8 = iVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  puVar2 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = (undefined1 *)0x4302c2;
  puStack_28 = (undefined1 *)0x4302ba;
  FUN_00402f10(iVar5,iVar4 << 2,puVar2);
  return;
}

