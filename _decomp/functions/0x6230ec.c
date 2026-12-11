// rea decompile_all
// name: FUN_006230ec
// address: 0x6230ec
// body: available
// range: 0x6230ec-0x623192 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x623114 (push 0x623193 followed by fs-segment stack chaining); handler 0x623193 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006230ec(int param_1,undefined4 param_2,short *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined *puVar4;
  undefined4 uVar5;
  short **ppsVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 local_34 [32];
  short *local_14;
  undefined *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_44 = (undefined1 *)0x623109;
  FUN_00405e38(local_34,PTR_DAT_004256c4);
  puStack_48 = &LAB_00623193;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = local_34 + 0x30;
  FUN_00621d04(param_1);
  local_10 = &DAT_00785658;
  local_c = 1;
  local_8 = 1;
  if (*param_3 == 9) {
    uVar2 = 8;
  }
  else {
    uVar2 = 4;
  }
  uVar9 = 0;
  puVar8 = local_34;
  uVar7 = 0;
  ppsVar6 = &local_14;
  uVar5 = 0;
  piVar1 = *(int **)(param_1 + 0x224);
  puVar4 = PTR_DAT_007865e8;
  local_14 = param_3;
  iVar3 = (**(code **)(*piVar1 + 0x18))();
  if (iVar3 != 0) {
    FUN_004b4104(iVar3,local_34);
  }
  *in_FS_OFFSET = piVar1;
  FUN_00405f08(local_34,PTR_DAT_004256c4,puVar4,&LAB_0062319a,uVar5,uVar2,ppsVar6,uVar7,puVar8,uVar9
              );
  return;
}

