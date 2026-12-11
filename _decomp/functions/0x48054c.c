// rea decompile_all
// name: FUN_0048054c
// address: 0x48054c
// body: available
// range: 0x48054c-0x480636 inclusive
// range: 0x480649-0x48066b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x480576 (push 0x48066c followed by fs-segment stack chaining); handler 0x48066c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4805ce (push 0x480637 followed by fs-segment stack chaining); handler 0x480637 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0048054c(char *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uVar5;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  double local_14;
  undefined4 local_8;
  
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_30 = (undefined1 *)0x48056b;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_34 = &LAB_0048066c;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_14 = 0.0;
  puStack_3c = &local_8;
  puStack_40 = (undefined1 *)0x480590;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040ca88(local_8,&local_18);
  puStack_40 = (undefined1 *)0x4805a2;
  FUN_004057fc(local_18,1,5);
  puStack_3c = (undefined4 *)0x4805aa;
  iVar2 = FUN_0040559c(local_8);
  if ((0 < iVar2) && ((*local_8 == '+' || (*local_8 == '-')))) {
    puStack_40 = &LAB_00480637;
    uStack_44 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_44;
    uVar5 = 0;
    puStack_3c = (undefined4 *)((int)register0x00000010 + -4);
    FUN_004057fc(local_8,4,2,&local_1c);
    uVar3 = FUN_0040d214(local_1c);
    FUN_004057fc(local_8,2,2,&local_20);
    uVar4 = FUN_0040d214(local_20);
    FUN_0040fbf0(uVar4,uVar3,0,uVar5);
    local_14 = (double)in_ST0;
    if (*local_8 == '-') {
      local_14 = -local_14;
    }
    *in_FS_OFFSET = uStack_44;
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = local_38;
  puStack_30 = &LAB_00480673;
  puStack_34 = (undefined1 *)0x480663;
  FUN_00405300(&local_20,3,puVar1);
  puStack_34 = (undefined1 *)0x48066b;
  FUN_004052dc(&local_8);
  return;
}

