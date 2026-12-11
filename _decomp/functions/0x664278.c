// rea decompile_all
// name: FUN_00664278
// address: 0x664278
// body: available
// range: 0x664278-0x6643d6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x664299 (push 0x6643d7 followed by fs-segment stack chaining); handler 0x6643d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00664278(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [16];
  undefined4 local_8;
  
  puStack_30 = local_18 + 0x14;
  local_20 = 0;
  local_1c = 0;
  local_8 = 0;
  puStack_34 = &LAB_006643d7;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x220) + 0x4c));
  (**(code **)(**(int **)(iVar1 + 0xc) + 8))(*(int **)(iVar1 + 0xc),*(undefined4 *)(param_1 + 0x68))
  ;
  if (*(char *)(param_1 + 0x20c) == '\0') {
    iVar1 = 0;
  }
  else {
    iVar1 = *(byte *)(param_1 + 0x1a5) + 1 +
            ((uint)(*(char *)(param_1 + 0x164) != '\0') + (uint)(*(char *)(param_1 + 0x163) != '\0')
            ) * (uint)(*(char *)(param_1 + 0x165) != '\0');
  }
  FUN_00407b64(iVar1 + 1,iVar1 + 1,
               (*(int *)(param_1 + 0x48) - iVar1) - *(int *)(*(int *)(param_1 + 0x230) + 0x48),
               local_18,*(int *)(param_1 + 0x4c) - iVar1);
  if (*(char *)(param_1 + 0x20d) == '\0') {
    FUN_0045a1b0(param_1,&local_8);
  }
  else {
    FUN_0045a1b0(param_1,&local_1c);
    iVar1 = FUN_0040559c(local_1c);
    if (0 < iVar1) {
      do {
        FUN_004054c4(&local_20,*(undefined1 *)(param_1 + 0x20d));
        FUN_004055a4(&local_8,local_20);
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  puVar8 = local_18;
  uVar2 = FUN_0051cb74(param_1,*(undefined1 *)(param_1 + 0x248));
  uVar2 = uVar2 & 0xfffffffb | 0x820;
  uVar7 = *(undefined4 *)(param_1 + 0x220);
  uVar3 = FUN_0056d5dc(uVar7);
  uVar6 = 0;
  uVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x220) + 0x4c));
  uVar5 = FUN_0040579c(local_8);
  FUN_00511c04(uVar4,uVar5,1,uVar6,uVar3,uVar7,uVar2,puVar8);
  puVar8 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006643de;
  puStack_34 = (undefined1 *)0x6643c6;
  FUN_004052dc(&local_20,uStack_38,puVar8);
  puStack_34 = (undefined1 *)0x6643ce;
  FUN_004052dc(&local_1c);
  puStack_34 = (undefined1 *)0x6643d6;
  FUN_004052dc(&local_8);
  return;
}

