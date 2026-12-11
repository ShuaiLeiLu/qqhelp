// rea decompile_all
// name: FUN_0064d280
// address: 0x64d280
// body: available
// range: 0x64d280-0x64d35e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64d297 (push 0x64d35f followed by fs-segment stack chaining); handler 0x64d35f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064d280(int *param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar4;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_1c = &LAB_0064d35f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1[0x6d] != 0) {
    FUN_00413aa4(param_1[0x6d],&LAB_0064d384,&DAT_0064d378,&local_c,DAT_0064d36c);
    FUN_00405b74(&local_8,local_c);
    FUN_00652280(param_1,local_8);
    puVar2 = puStack_18;
  }
  puStack_18 = puVar2;
  if (*(char *)(param_1[0x76] + 0x15) != '\0') {
    FUN_00652098(param_1);
    iVar3 = FUN_00429bc8();
    if (iVar3 == 0) {
      FUN_0064d68c(param_1);
    }
  }
  if (((char)param_1[0x2a] != '\0') && (param_1[0x1e] != 0)) {
    FUN_0064f894(param_1,param_1[0x1e]);
  }
  puVar4 = &local_10;
  piVar1 = (int *)param_1[0x5e];
  (**(code **)(*piVar1 + 0xf8))();
  FUN_00407410();
  if ((short)local_10 != 0) {
    (**(code **)(*param_1 + 0x1c8))();
  }
  *in_FS_OFFSET = piVar1;
  FUN_004052dc(&local_c,piVar1,puVar4,&LAB_0064d366);
  FUN_004059e8(&local_8);
  return;
}

