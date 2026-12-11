// rea decompile_all
// name: FUN_00413aa4
// address: 0x413aa4
// body: available
// range: 0x413aa4-0x413bc6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x413ac9 (push 0x413bc7 followed by fs-segment stack chaining); handler 0x413bc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00413aa4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 byte param_5)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_00413bc7;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_3;
  if ((param_5 & 2) == 0) {
    FUN_00405374(&local_c,param_1);
    FUN_00405374(&local_10,param_2);
  }
  else {
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0040c978(param_1,&local_c);
    FUN_0040c978(param_2,&local_10);
  }
  FUN_00405374(&local_14,param_1);
  FUN_004052dc(param_4);
  do {
    if (local_c == 0) {
LAB_00413bac:
      puVar1 = puStack_28;
      *in_FS_OFFSET = uStack_30;
      puStack_28 = &LAB_00413bce;
      puStack_2c = (undefined1 *)0x413bc6;
      FUN_00405300(&local_18,4,puVar1);
      return;
    }
    iVar2 = FUN_004132b0(local_10,local_c);
    if (iVar2 == 0) {
      FUN_004055a4(param_4,local_14);
      goto LAB_00413bac;
    }
    FUN_004057fc(local_14,1,iVar2 + -1,&local_18);
    FUN_0040565c(param_4,3);
    puVar4 = &local_14;
    iVar3 = FUN_0040559c(param_2);
    FUN_004057fc(local_14,iVar3 + iVar2,0x7fffffff,puVar4);
    if ((param_5 & 1) == 0) {
      FUN_004055a4(param_4,local_14);
      goto LAB_00413bac;
    }
    piVar5 = &local_c;
    iVar3 = FUN_0040559c(local_10);
    FUN_004057fc(local_c,iVar3 + iVar2,0x7fffffff,piVar5);
  } while( true );
}

