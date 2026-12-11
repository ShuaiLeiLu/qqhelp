// rea decompile_all
// name: FUN_00635604
// address: 0x635604
// body: available
// range: 0x635604-0x6357a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63562c (push 0x6357a6 followed by fs-segment stack chaining); handler 0x6357a6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00635604(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int iVar6;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 local_2c;
  int local_28;
  undefined1 local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  local_38 = 0;
  local_34 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_4c = &LAB_006357a6;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  local_c = param_2;
  local_8 = param_1;
  iVar3 = FUN_00429bc8(param_2);
  if (-1 < iVar3 + -1) {
    local_14 = 0;
    local_20 = iVar3;
    do {
      iVar3 = FUN_00635268(local_c,local_14);
      FUN_004055e8(&local_18,local_8,*(undefined4 *)(iVar3 + 0xc));
      (**(code **)(**(int **)(param_4 + -4) + 0x3c))(*(int **)(param_4 + -4),local_18,iVar3);
      cVar2 = FUN_00634c6c(iVar3);
      if (cVar2 != '\0') {
        if (*(char *)(iVar3 + 0x21) == '\x1b') {
          uVar4 = FUN_00634c34(iVar3);
          iVar5 = FUN_00635268(uVar4,0);
          iVar3 = FUN_00634bc4(iVar3);
          if (-1 < iVar3 + -1) {
            local_10 = 0;
            do {
              local_30 = local_18;
              local_2c = 0xb;
              local_28 = local_10;
              local_24 = 0;
              FUN_0040e878(s__s__d__006357bc,&local_30,1,&local_1c);
              (**(code **)(**(int **)(param_4 + -4) + 0x3c))(*(int **)(param_4 + -4),local_1c,iVar5)
              ;
              if (*(char *)(iVar5 + 0x21) == '\x1a') {
                iVar6 = param_4;
                uVar4 = FUN_00634c34(iVar5);
                FUN_004055e8(&local_34,local_1c,&LAB_006357cc,uVar4,iVar6);
                FUN_00635604(local_34,uVar4);
              }
              local_10 = local_10 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
          }
        }
        else if ((*(byte *)(iVar3 + 0x22) & 0x10) == 0) {
          uVar4 = FUN_00634c34(iVar3);
          FUN_0040565c(&local_38,3);
          FUN_00635604(local_38,uVar4);
        }
        else {
          uVar4 = FUN_00634c34(iVar3);
          FUN_00635604(0,uVar4);
        }
      }
      local_14 = local_14 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != 0);
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_006357ad;
  puStack_4c = (undefined1 *)0x635798;
  FUN_00405300(&local_38,2,puVar1);
  puStack_4c = (undefined1 *)0x6357a5;
  FUN_00405300(&local_1c,2);
  return;
}

