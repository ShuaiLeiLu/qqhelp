// rea decompile_all
// name: FUN_00634fa8
// address: 0x634fa8
// body: available
// range: 0x634fa8-0x6350b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x634fc3 (push 0x6350b8 followed by fs-segment stack chaining); handler 0x6350b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00634fa8(int param_1,undefined4 param_2,undefined4 param_3,char param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_38;
  undefined4 **ppuStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined1 local_18;
  int local_14;
  undefined1 local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_30 = &LAB_006350b8;
  ppuStack_34 = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = &ppuStack_34;
  uStack_38 = param_5;
  local_8 = FUN_00634dc0(param_1);
  if ((param_4 != '\0') && (cVar2 = FUN_00634c6c(param_1), cVar2 != '\0')) {
    if (*(char *)(param_1 + 0x21) == '\x1b') {
      if (*(char *)(*(int *)(*(int *)(param_1 + 4) + 0x1c) + 0xaa) == '\0') {
        iVar3 = FUN_00634bc4(param_1);
      }
      else {
        iVar3 = 1;
      }
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          ppuStack_34 = &local_c;
          local_1c = *(undefined4 *)(local_8 + 0x38);
          local_18 = 0xb;
          local_10 = 0;
          local_14 = iVar5;
          FUN_0040e878(s__s__d__006350d4,&local_1c,1);
          ppuStack_34 = (undefined4 **)local_c;
          uStack_38 = 1;
          uVar4 = FUN_00634c34(param_1);
          uVar4 = FUN_00635268(uVar4,0);
          FUN_00634fa8(uVar4,0,local_8);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    else {
      FUN_00634c34(param_1);
      iVar3 = FUN_00429bc8();
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          uVar7 = 0;
          uVar6 = 1;
          uVar4 = FUN_00634c34(param_1);
          uVar4 = FUN_00635268(uVar4,iVar5);
          FUN_00634fa8(uVar4,0,local_8,uVar6,uVar7);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006350bf;
  ppuStack_34 = (undefined4 **)0x6350b7;
  FUN_004052dc(&local_c,uStack_38,puVar1);
  return;
}

