// rea decompile_all
// name: FUN_0055eb08
// address: 0x55eb08
// body: available
// range: 0x55eb08-0x55ec6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55eb22 (push 0x55ec6f followed by fs-segment stack chaining); handler 0x55ec6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055eb08(int param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_24 = &LAB_0055ec6f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_00405330(param_2,*(undefined4 *)(param_1 + 0x38));
  iVar2 = FUN_004058e0(&DAT_0055ec84,*param_2);
  if (iVar2 == 1) {
    FUN_0055b3a0(&local_8);
    uVar3 = FUN_0040559c(local_8);
    FUN_0040583c(&local_8,uVar3,1);
    while( true ) {
      iVar2 = FUN_0040559c(local_8);
      if (*(char *)(local_8 + -1 + iVar2) == '/') break;
      iVar2 = FUN_0040559c(local_8);
      if (*(char *)(local_8 + -1 + iVar2) == '\\') break;
      uVar3 = FUN_0040559c(local_8);
      FUN_0040583c(&local_8,uVar3,1);
    }
    FUN_0040583c(param_2,1,3);
    FUN_004055e8(param_2,local_8,*param_2);
  }
  else {
    iVar2 = FUN_004058e0(&DAT_0055ec90,*param_2);
    if (iVar2 != 1) {
      iVar2 = FUN_004058e0(&DAT_0055ec9c,*param_2);
      bVar4 = iVar2 == 1;
      if (!bVar4) {
        FUN_004056e8(&DAT_0055eca8,*param_2);
        if (bVar4) {
          FUN_0055b3a0(param_2);
        }
        else {
          iVar2 = FUN_004058e0(&DAT_0055ecb4,*param_2);
          if (iVar2 < 1) {
            iVar2 = FUN_004058e0(&DAT_0055ecc0,*param_2);
            if (iVar2 < 1) {
              FUN_0055b3a0(&local_10);
              FUN_004055e8(param_2,local_10,*param_2);
            }
          }
        }
        goto LAB_0055ec4a;
      }
    }
    FUN_0040583c(param_2,1,2);
    FUN_0055b3a0(&local_c);
    FUN_004055e8(param_2,local_c,*param_2);
  }
LAB_0055ec4a:
  FUN_0055b2f4(*param_2,&local_14);
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0055ec76;
  puStack_24 = (undefined1 *)0x55ec6e;
  FUN_00405300(&local_14,4,puVar1);
  return;
}

