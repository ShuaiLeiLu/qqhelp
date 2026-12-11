// rea decompile_all
// name: FUN_005473a4
// address: 0x5473a4
// body: available
// range: 0x5473a4-0x54756c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5473c8 (push 0x54756d followed by fs-segment stack chaining); handler 0x54756d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005473a4(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 *puVar6;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  char local_11;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_28 = 0;
  local_20 = 0;
  local_1c = 0;
  puStack_3c = &LAB_0054756d;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x7c) + 0xc0));
  if (iVar2 != 0) {
    local_8 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    puVar6 = &local_1c;
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x7c) + 0xc0));
    FUN_0055ecd4(uVar3,local_8,2,puVar6);
    local_11 = '\0';
    iVar2 = (**(code **)(*local_8 + 0x14))();
    if (0 < iVar2) {
      local_10 = (int *)FUN_0046a51c(PTR_PTR_00468ff0,1,param_1);
      FUN_0046c470(local_10,*(undefined4 *)PTR_DAT_007870c4);
      (**(code **)(*local_10 + 0x18))(local_10,s_SkinSelectItem_00547584);
      FUN_0046c794(*(undefined4 *)(param_1 + 0x34),0,local_10);
      FUN_0046d7fc(*(undefined4 *)(param_1 + 0x34),local_10);
      iVar2 = (**(code **)(*local_8 + 0x14))();
      if (-1 < iVar2 + -1) {
        local_c = 0;
        local_18 = iVar2;
        do {
          piVar4 = (int *)FUN_0046a51c(PTR_PTR_00468ff0,1,param_1);
          (**(code **)(*local_8 + 0xc))(local_8,local_c,&local_20);
          FUN_0046c470(piVar4,local_20);
          piVar4[0x23] = param_1;
          piVar4[0x22] = (int)&LAB_0054767c;
          FUN_0040d0a8(local_c,&local_28);
          FUN_004055e8(&local_24,s_SkinSelectItem_00547584,local_28);
          (**(code **)(*piVar4 + 0x18))(piVar4,local_24);
          FUN_0046cbd4(piVar4,1);
          uVar5 = local_11 == '\0';
          if ((bool)uVar5) {
            iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x7c) + 0xc0));
            FUN_004056e8(piVar4[0xc],*(undefined4 *)(iVar2 + 0x34));
            if ((bool)uVar5) {
              FUN_0046c4e0(piVar4,1);
              local_11 = '\x01';
            }
          }
          if ((local_c != 0) && (local_c % 0x14 == 0)) {
            FUN_0046c460(piVar4,1);
          }
          FUN_0046c984(local_10,piVar4);
          local_c = local_c + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
    }
    FUN_00414340(&local_8);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00547574;
  puStack_3c = (undefined1 *)0x54756c;
  FUN_00405300(&local_28,4,puVar1);
  return;
}

