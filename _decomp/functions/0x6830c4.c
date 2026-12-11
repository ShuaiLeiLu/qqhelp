// rea decompile_all
// name: FUN_006830c4
// address: 0x6830c4
// body: available
// range: 0x6830c4-0x6832fb inclusive
// range: 0x683317-0x68331c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6830d8 (push 0x68330d followed by fs-segment stack chaining); handler 0x68330d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x683154 (push 0x6832fc followed by fs-segment stack chaining); handler 0x6832fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006830c4(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = &LAB_0068330d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_24 = (undefined1 *)0x6830e2;
  iVar2 = FUN_00668bc0(param_1);
  if (iVar2 < 0) {
    *in_FS_OFFSET = uStack_20;
    return;
  }
  puStack_24 = (undefined1 *)0x683100;
  iVar3 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9f0));
  if (iVar3 != 0) {
    puStack_24 = (undefined1 *)0x68310f;
    uVar4 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9f0));
    puStack_24 = (undefined1 *)0x683116;
    FUN_00495f98(uVar4,0);
    puStack_24 = (undefined1 *)0x683121;
    uVar4 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x9f0));
    puStack_24 = (undefined1 *)0x68312d;
    FUN_004960e0(uVar4,3,0);
    puStack_24 = (undefined1 *)0x68313a;
    FUN_00499cec(*(undefined4 *)(param_1 + 0x9f0),0);
  }
  puStack_24 = (undefined1 *)0x683146;
  iVar3 = FUN_006549a0(PTR_DAT_006542d8,1);
  puStack_28 = &LAB_006832fc;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  uVar4 = FUN_00668b9c(param_1);
  FUN_006556a4(uVar4,iVar2,iVar3);
  iVar2 = (**(code **)(**(int **)(param_1 + 0x9e8) + 0xcc))();
  if (iVar2 == 1) {
    iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        if (0 < *(int *)(iVar3 + 0xc)) {
          iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
          if (**(int **)(iVar5 + 0xc) == *(int *)(iVar3 + 0xc)) {
            uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
            FUN_004960e0(uVar4,3,1);
            FUN_00556a24(*(undefined4 *)(param_1 + 0x9f0),iVar6);
            uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
            FUN_00495f98(uVar4,&LAB_00683328);
            (**(code **)(**(int **)(param_1 + 0x9f0) + 0x80))();
            break;
          }
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  iVar2 = (**(code **)(**(int **)(param_1 + 0x9f4) + 0xcc))();
  if (iVar2 == 5) {
    iVar2 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        if (0 < *(int *)(iVar3 + 0x14)) {
          iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
          if (**(int **)(iVar5 + 0xc) == *(int *)(iVar3 + 0x14)) {
            uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
            FUN_004960e0(uVar4,3,1);
            FUN_00556a24(*(undefined4 *)(param_1 + 0x9f0),iVar6);
            uVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x9f0) + 0x22c),iVar6);
            FUN_00495f98(uVar4,&LAB_00683328);
            (**(code **)(**(int **)(param_1 + 0x9f0) + 0x80))();
            break;
          }
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &DAT_00683303;
  puStack_28 = (undefined1 *)0x6832fb;
  FUN_004043ac(iVar3,uStack_2c,puVar1);
  return;
}

