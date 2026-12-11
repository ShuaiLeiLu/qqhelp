// rea decompile_all
// name: FUN_00640158
// address: 0x640158
// body: available
// range: 0x640158-0x6401fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x640197 (push 0x6401ff followed by fs-segment stack chaining); handler 0x6401ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640158(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x640170;
  uVar2 = FUN_006406e4(param_1,param_2);
  puStack_1c = (undefined1 *)0x64017b;
  uVar2 = FUN_00404568(uVar2,PTR_PTR_00631c78);
  puStack_1c = (undefined1 *)0x640189;
  piVar3 = (int *)(**(code **)(*param_1 + 0x214))(param_1,uVar2,0);
  puStack_20 = &LAB_006401ff;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = (**(code **)*piVar3)();
  if (0 < iVar4) {
    iVar5 = FUN_00406858(*param_3);
    if (iVar5 <= iVar4) {
      iVar5 = iVar4;
      if (iVar4 < 0) {
        iVar5 = iVar4 + 3;
      }
      FUN_00406a34(param_3,PTR_LAB_006338d8,1,(iVar5 >> 2) + iVar4);
    }
    (**(code **)(*piVar3 + 0xc))(piVar3,*param_3,iVar4);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00640206;
  puStack_20 = (undefined1 *)0x6401fe;
  FUN_004043ac(piVar3,uStack_24,puVar1);
  return;
}

