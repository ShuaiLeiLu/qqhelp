// rea decompile_all
// name: FUN_006348a0
// address: 0x6348a0
// body: available
// range: 0x6348a0-0x63496e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6348c9 (push 0x63496f followed by fs-segment stack chaining); handler 0x63496f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006348a0(int param_1,int *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 uStack_228;
  undefined1 *puStack_224;
  undefined1 *puStack_220;
  undefined4 local_210;
  undefined1 local_20c [256];
  undefined1 local_10c [256];
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_220 = local_10c + 0x108;
  local_8 = 0;
  local_c = 0;
  local_210 = 0;
  puStack_224 = &LAB_0063496f;
  uStack_228 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_228;
  puVar2 = local_10c + 0x108;
  if ((param_2[3] == 0) && (puVar2 = local_10c + 0x108, *(int *)(param_1 + 0x1c) != 0)) {
    puVar2 = local_10c;
    FUN_004042fc(*param_2,local_20c,0,puVar2,*(undefined4 *)(*(int *)(param_1 + 0x1c) + 8));
    FUN_00403124(local_20c,2,5,puVar2);
    FUN_00405540(&local_c,local_10c);
    uVar3 = local_c;
    FUN_0040d0a8(param_2[2] + 1,&local_210);
    uVar1 = local_210;
    FUN_0040565c(&local_8,3);
    (**(code **)(*param_2 + 0x18))(param_2,local_8,*param_2,uVar1,uVar3);
    puVar2 = puStack_220;
  }
  puStack_220 = puVar2;
  puVar2 = puStack_220;
  *in_FS_OFFSET = uStack_228;
  puStack_220 = &LAB_00634976;
  puStack_224 = (undefined1 *)0x63495e;
  FUN_004052dc(&local_210,uStack_228,puVar2);
  puStack_224 = (undefined1 *)0x634966;
  FUN_004052dc(&local_c);
  puStack_224 = (undefined1 *)0x63496e;
  FUN_004052dc(&local_8);
  return;
}

