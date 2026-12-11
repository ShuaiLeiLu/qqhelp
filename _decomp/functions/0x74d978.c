// rea decompile_all
// name: FUN_0074d978
// address: 0x74d978
// body: available
// range: 0x74d978-0x74daf3 inclusive
// range: 0x74dafb-0x74db04 inclusive
// range: 0x74db0f-0x74db57 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d9b1 (push 0x74db58 followed by fs-segment stack chaining); handler 0x74db58 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d9bf (push 0x74db05 followed by fs-segment stack chaining); handler 0x74db05 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74da04 (push 0x74daf4 followed by fs-segment stack chaining); handler 0x74daf4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074d978(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 extraout_EDX;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined1 **ppuVar7;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (undefined1 *)0x74d998;
  local_8 = param_2;
  FUN_00407374(param_2);
  local_20 = (undefined1 *)0x74d9a6;
  FUN_00405e38((int)register0x00000010 + -0x1c,PTR_DAT_005e580c);
  local_24 = &LAB_0074db58;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_0074db05;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_1 + 0x68c) == 0) {
    puStack_38 = (undefined1 *)0x74d9d8;
    local_2c = (undefined1 *)((int)register0x00000010 + -4);
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005e5b04(&DAT_0074db6c,&local_20);
    puStack_38 = (undefined1 *)0x74d9e6;
    FUN_00407318(param_1 + 0x68c,local_20);
  }
  puStack_38 = (undefined1 *)0x74d9f1;
  cVar2 = FUN_005e5b6c(local_8,(int)register0x00000010 + -0x1c);
  puVar1 = local_20;
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_34;
    *in_FS_OFFSET = local_28;
    local_20 = &LAB_0074db5f;
    local_24 = (undefined1 *)0x74db29;
    FUN_00405a00(&local_30,3,puVar1);
    local_24 = (undefined1 *)0x74db31;
    FUN_004052dc(&local_24);
    local_24 = (undefined1 *)0x74db39;
    FUN_00407300(&local_20);
    local_24 = (undefined1 *)0x74db47;
    FUN_00405f08((int)register0x00000010 + -0x1c,PTR_DAT_005e580c);
    local_24 = (undefined1 *)0x74db4f;
    FUN_004052dc(&local_c);
    local_24 = (undefined1 *)0x74db57;
    FUN_00407300(&local_8);
    return;
  }
  puStack_3c = &LAB_0074daf4;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    iVar5 = FUN_00405d80(u_crop__0074db78,unaff_EDI);
    if (iVar5 == 1) {
      puVar6 = &local_28;
      iVar5 = FUN_00405b94(unaff_EDI);
      FUN_00405d34(unaff_EDI,6,iVar5 + -5,puVar6);
      FUN_00405564(&local_24,local_28);
      uVar3 = FUN_0040d250(local_24,0);
      iVar5 = FUN_007087d8(param_1,uVar3);
      if (iVar5 != 0) {
        uVar3 = (**(code **)(*unaff_ESI + 0x80))();
        *(undefined4 *)(iVar5 + 8) = uVar3;
      }
    }
    iVar5 = FUN_00405d80(&PTR_LAB_0074db88,unaff_EDI);
    if (iVar5 == 1) {
      ppuVar7 = &local_2c;
      iVar5 = FUN_00405b94(unaff_EDI);
      FUN_00405d34(unaff_EDI,4,iVar5 + -3,ppuVar7);
      FUN_00405564(&local_c,local_2c);
      uVar4 = (**(code **)(*unaff_ESI + 0x80))();
      uVar3 = extraout_EDX;
      FUN_00405b74(&local_30,local_c);
      iVar5 = **(int **)(param_1 + 0x68c);
      (**(code **)(iVar5 + 0x38))(*(int **)(param_1 + 0x68c),local_30,iVar5,uVar4,uVar3);
    }
    cVar2 = FUN_005e5c14((int)register0x00000010 + -0x1c);
    puVar1 = puStack_38;
  } while (cVar2 != '\0');
  *in_FS_OFFSET = uStack_40;
  puStack_38 = (undefined1 *)0x74dafb;
  puStack_3c = (undefined1 *)0x74daf3;
  FUN_005e5c8c((int)register0x00000010 + -0x1c,uStack_40,puVar1);
  return;
}

