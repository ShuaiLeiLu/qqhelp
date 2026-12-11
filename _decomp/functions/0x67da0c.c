// rea decompile_all
// name: FUN_0067da0c
// address: 0x67da0c
// body: available
// range: 0x67da0c-0x67dada inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x67da22 (push 0x67dadb followed by fs-segment stack chaining); handler 0x67dadb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0067da0c(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_1c = &LAB_0067dadb;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar3 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  if (cVar3 == '\0') {
    *(undefined4 *)(*(int *)(param_1 + 0x9d4) + 0xc) = 0;
  }
  else {
    *(undefined4 *)(*(int *)(param_1 + 0x9d4) + 0xc) = 1;
  }
  piVar1 = *(int **)(param_1 + 0x9b8);
  uVar4 = (**(code **)(*piVar1 + 0xcc))();
  piVar1 = (int *)piVar1[0x8f];
  puVar5 = (undefined4 *)(**(code **)(*piVar1 + 0x18))(piVar1,uVar4);
  uVar4 = *puVar5;
  uVar6 = (**(code **)(**(int **)(param_1 + 0x9d4) + 200))();
  FUN_0040d0a8(uVar4,&local_c);
  FUN_004055a4(&local_c,s__cache_SameToPre_0067daf0);
  FUN_00405b74(&local_8,local_c);
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
            (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_8,uVar6);
  FUN_0067cedc(param_1,param_1);
  puVar2 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0067dae2;
  puStack_1c = (undefined1 *)0x67dad2;
  FUN_004052dc(&local_c,uStack_20,puVar2);
  puStack_1c = (undefined1 *)0x67dada;
  FUN_004059e8(&local_8);
  return;
}

