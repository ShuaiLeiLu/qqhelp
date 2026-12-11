// rea decompile_all
// name: FUN_004abda4
// address: 0x4abda4
// body: available
// range: 0x4abda4-0x4abe8d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4abdbd (push 0x4abe8e followed by fs-segment stack chaining); handler 0x4abe8e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004abda4(undefined4 param_1,char param_2,int *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  int *piVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_004abe8e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar5 = &DAT_004abea4;
  puVar4 = &DAT_004abeb0;
  FUN_0040565c(param_3,3,param_3,&DAT_004abeb0,param_1);
  if (param_2 != '\0') {
    FUN_004055a4(param_3,&DAT_004abebc);
  }
  FUN_0040c860(*(undefined4 *)(param_4 + -4),&local_8);
  iVar1 = FUN_004058e0(*param_3,local_8);
  if (iVar1 == 0) {
    FUN_004052dc(param_3);
  }
  else {
    iVar2 = FUN_0040559c(*param_3);
    iVar1 = iVar1 + iVar2;
    piVar3 = param_3;
    iVar2 = FUN_0040559c(*(undefined4 *)(param_4 + -4));
    FUN_004057fc(*(undefined4 *)(param_4 + -4),iVar1,(iVar2 - iVar1) + 1,piVar3);
    if (*param_3 != 0) {
      iVar2 = FUN_0040559c(*param_3);
      if (0 < iVar2) {
        iVar1 = 1;
        do {
          if (((param_2 != '\0') && (*(char *)(*param_3 + -1 + iVar1) == '}')) ||
             ((param_2 == '\0' && (*(byte *)(*param_3 + -1 + iVar1) < 0x20)))) break;
          iVar1 = iVar1 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      FUN_004057fc(*param_3,1,iVar1 + -1,param_3);
    }
  }
  *in_FS_OFFSET = puVar4;
  FUN_004052dc(&local_8,puVar4,puVar5,&LAB_004abe95);
  return;
}

